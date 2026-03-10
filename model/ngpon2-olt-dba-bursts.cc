/* -*-  Mode: C++; c-file-style: "gnu"; indent-tabs-mode:nil; -*- */
/*
 * Copyright (c) 2020 Yu Nakayama and Ryoma Yasunaga
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation;
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 *
 * Author: Yu Nakayama <yu.nakayama@neko9.org>
 */

#include "ns3/log.h"

#include "ngpon2-olt-dba-bursts.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltDbaBursts");

namespace ns3{

Ngpon2OltDbaBursts::Ngpon2OltDbaBursts (): m_dbaPerBurstInfos(0), m_servedTconts(16384, false), m_nullPerBurstInfo(0)
{
}
Ngpon2OltDbaBursts::~Ngpon2OltDbaBursts ()
{
}

void 
Ngpon2OltDbaBursts::ClearBurstInfoList( )
{
  NS_LOG_FUNCTION(this);
  m_dbaPerBurstInfos.clear();
  std::fill(m_servedTconts.begin(), m_servedTconts.end(), false);
}

bool
Ngpon2OltDbaBursts::IsNewBurstNecessary(const Ptr<Ngpon2TcontOlt>& tcont)
{
  NS_LOG_FUNCTION(this);

  uint16_t onuId = tcont->GetOnuId();

  std::list< Ptr<Ngpon2OltDbaPerBurstInfo> >::iterator it, end;
  it = m_dbaPerBurstInfos.begin();
  end = m_dbaPerBurstInfos.end();
  while(it!=end)
  {
    Ptr<Ngpon2OltDbaPerBurstInfo> perBurstInfo = *it;
    if(perBurstInfo->GetOnuId()==onuId)
    {
      if(perBurstInfo->GetBwAllocNumber() < Ngpon2OltDbaPerBurstInfo::MAX_TCONT_PER_BURST)
      {
        return false;
      }
    }
    it++;
  }
  return true;
}

const Ptr<Ngpon2OltDbaPerBurstInfo> 
Ngpon2OltDbaBursts::GetBurstInfo4TcontOlt(const Ptr<Ngpon2TcontOlt>& tcont)
{
  NS_LOG_FUNCTION(this);

  uint16_t onuId = tcont->GetOnuId();
  uint32_t num4Onu = 0;

  std::list< Ptr<Ngpon2OltDbaPerBurstInfo> >::iterator it, end;
  it = m_dbaPerBurstInfos.begin();
  end = m_dbaPerBurstInfos.end();
  while(it!=end)
  {
    Ptr<Ngpon2OltDbaPerBurstInfo> perBurstInfo = *it;
    if(perBurstInfo->GetOnuId()==onuId)
    {
      if(perBurstInfo->GetBwAllocNumber() < Ngpon2OltDbaPerBurstInfo::MAX_TCONT_PER_BURST)
      {
        m_dbaPerBurstInfos.erase(it);
        m_dbaPerBurstInfos.push_front(perBurstInfo);
        return perBurstInfo;
      }
      else num4Onu += perBurstInfo->GetBwAllocNumber();
    }
    it++;
  }

  if(num4Onu < MAX_TCONT_PER_ONU)
  {
    Ptr<Ngpon2OltDbaPerBurstInfo> perBurstInfo = Create<Ngpon2OltDbaPerBurstInfo> ();
    m_dbaPerBurstInfos.push_front(perBurstInfo);
    return perBurstInfo;
  } else return m_nullPerBurstInfo;  //no more bandwidth allocation for this ONU
}

const Ptr<Ngpon2FsBwmap>
Ngpon2OltDbaBursts::ProduceBwmapFromBursts(uint64_t now, uint16_t extraAllocationInLastBwmap, uint16_t usFrameSize)
{
  NS_LOG_FUNCTION(this);
  NS_ASSERT_MSG((extraAllocationInLastBwmap<(usFrameSize-10)), "the last BWMAP over-allocated too much!!!");

  Ptr<Ngpon2FsBwmap> map = Create<Ngpon2FsBwmap>();

  if(m_dbaPerBurstInfos.size()==0) return map;
  else if(m_dbaPerBurstInfos.size()==1)
  {
    uint16_t startTime = extraAllocationInLastBwmap;

    const Ptr<Ngpon2OltDbaPerBurstInfo>& perBurstInfo = m_dbaPerBurstInfos.front();
    startTime += perBurstInfo->GetGapPhyOverhead( );
    if(startTime>=usFrameSize)
    {//The last bwmap has over-allocated too much. return one empty bwmap.
      return map;
    } 
    else
    {   
      perBurstInfo->PutAllBwAllocIntoBwmap(map, startTime, now);
      return map;
    }
  } else
  {
    uint16_t startTime = extraAllocationInLastBwmap;

    //When added bwalloc into the bursts, we maintain the last modified burst as the head of the list.
    //Thus, we should process the list from the tail to the head so that the last modified burst will be the last one in the BWMAP.
    //Otherwise, if the last modified one has over-allocated the upstream frame, 
    //some short bursts that are behind the last modified one in bwmap may be in trouble.
    //their starttime might be larger than usFrameSize and the corresponding bursts cannot be received correctly by the OLT.
    std::list< Ptr<Ngpon2OltDbaPerBurstInfo> >::reverse_iterator rit, rend;
    rit = m_dbaPerBurstInfos.rbegin();
    rend = m_dbaPerBurstInfos.rend();
    while(rit!=rend)
    {
      startTime += (*rit)->GetGapPhyOverhead( );
      NS_ASSERT_MSG((startTime<usFrameSize), "StartTime in the BWMAP to be generated is large than the upstream frame size!!!");
    
      (*rit)->PutAllBwAllocIntoBwmap(map, startTime, now);
      startTime -= (*rit)->GetGapPhyOverhead( );
      startTime += (*rit)->GetFinalBurstSize( );

      rit++;
    }

    return map;
  }
}

bool
Ngpon2OltDbaBursts::CheckServedTcont(uint64_t allocId)
{
  return m_servedTconts[allocId];
}

void
Ngpon2OltDbaBursts::SetServedTcont(uint64_t allocId)
{
  m_servedTconts[allocId]=true;
}




}//namespace ns3
