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
 *         Ryoma Yasunaga <ryoma.yasunaga@neko9.org>
 */

#include "ns3/log.h"
#include "ns3/simulator.h"

#include "ngpon2-olt-dba-engine.h"
#include "ngpon2-olt-dwa-engine.h"
#include "ngpon2-olt-net-device.h"
#include "ngpon2-olt-dba-monitor.h"
#include "ngpon2-channel.h"

#include <fstream>
#include <iostream>




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltDbaEngine");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OltDbaEngine);

TypeId 
Ngpon2OltDbaEngine::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OltDbaEngine")
    .SetParent<Ngpon2OltEngine> ()
  ;
  return tid;
}
TypeId
Ngpon2OltDbaEngine::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OltDbaEngine::Ngpon2OltDbaEngine (): m_bursts(), m_servedBwmaps(0), m_nullBwmap(0),
  m_extraInLastBwmap(0),
  m_dsFrameSlotSizeInNano (0), m_logicRtt (0), m_usRate(0)
{
  m_servedBwmaps.clear();
}
Ngpon2OltDbaEngine::~Ngpon2OltDbaEngine ()
{
}




void 
Ngpon2OltDbaEngine::ReceiveStatusReport (const Ptr<Ngpon2FsDbru>& report, uint16_t onuId, uint16_t allocId)
{
  NS_LOG_FUNCTION(this);

  const Ptr<Ngpon2TcontOlt>& tcont = (m_device->GetConnManager( ))->GetTcontById (allocId);
  if(tcont != 0)
  {
    uint64_t nowNano = Simulator::Now().GetNanoSeconds();
    tcont->ReceiveStatusReport (report, nowNano);
    
    const Ptr<Ngpon2OltDbaMonitor>& dbaMonitor = m_device->GetDbaMonitor ( );
    dbaMonitor->MonitorStatusReport(m_channelId, report, onuId, allocId);
  }
}

const Ptr<Ngpon2FsBwmap> 
Ngpon2OltDbaEngine::GenerateBwMap ()  //unit:TQ;
{
  NS_LOG_FUNCTION(this);

  uint64_t nowNano = Simulator::Now().GetNanoSeconds();

  const Ptr<Ngpon2OltPloamEngine>& ploamEngine = m_device->GetPloamEngine(m_channelId);
  const Ptr<Ngpon2OltDwaEngine>& dwaEngine = m_device->GetDwaEngine ( );
  const Ptr<Ngpon2OltDbaMonitor>& dbaMonitor = m_device->GetDbaMonitor ( );

  const Ptr<Ngpon2Phy>& commonPhy = m_device->GetNgpon2Phy();
  //uint32_t usPhyFrameSize = commonPhy->GetUsPhyFrameSizeInWord();
  uint32_t usPhyFrameSize = commonPhy->GetUsPhyFrameSizeInTQ();
	//TQ:2.5Gbps -> 10Gbps, yasunaga
  uint16_t guardTime = commonPhy->GetUsMinimumGuardTime ();

  //carry out initialization before the loop
  m_bursts.ClearBurstInfoList( );
  uint32_t numScheduledTconts= 0;
  Prepare2ProduceBwmap ( );
  Ptr<Ngpon2TcontOlt> tcontOlt = GetFirstTcontOlt ( );

  uint16_t allocatedSize = m_extraInLastBwmap;
  NS_ASSERT_MSG((m_extraInLastBwmap < (usPhyFrameSize - 10)), "the last bwmap over-allocated too much!!!");

  do 
  {
    uint32_t size2Assign = CalculateAmountData2Upload (tcontOlt, allocatedSize, nowNano);
    dbaMonitor->MonitorDbruForBwMapGeneration(tcontOlt->GetAllocId(), tcontOlt->GetOnuId(), tcontOlt->GetLatestBufOccupancyReport());

    //limit the over-allocation to one half of the upstream frame size.
    uint32_t largestAssign = (3 * usPhyFrameSize) / 2 - allocatedSize;
    if(size2Assign > largestAssign) size2Assign = largestAssign;

    const Ptr<Ngpon2Channel>& ch = dwaEngine->GetEnabledChannel(tcontOlt);
    Ngpon2OltDwaEngine::E_oltState state = dwaEngine->GetOnuState (tcontOlt->GetOnuId(), m_channelId);
    
    if(numScheduledTconts < MAX_TCONT_PER_BWMAP && m_channelId == ch->GetChannelId())
    {
      Ptr<Ngpon2OltDbaPerBurstInfo> perBurstInfo = m_bursts.GetBurstInfo4TcontOlt(tcontOlt);
      if(perBurstInfo!=0)
      {
        SetServedTcont(tcontOlt->GetAllocId());
        const Ptr<Ngpon2LinkInfo>& linkInfo = ploamEngine->GetLinkInfo(tcontOlt->GetOnuId());
        
        bool ploamFlag = false;
        if(state == Ngpon2OltDwaEngine::E_redirecting)
        {
          ploamFlag = true;
        }
        else if(state == Ngpon2OltDwaEngine::E_expecting)
        {
          size2Assign = 0;
          ploamFlag = true;
        }
        else
        {
          ploamFlag = linkInfo->GetPloamExistAtOnu4OLT();
        }
        
        if(ploamFlag == true || size2Assign > 0)
        {
          if(perBurstInfo->GetBwAllocNumber() == 0)
          {
            perBurstInfo->Initialize(tcontOlt->GetOnuId(), ploamFlag, linkInfo->GetCurrentProfile(), guardTime, commonPhy->GetUsFecBlockDataSize(), commonPhy->GetUsFecBlockSize());
            
            //Create the first bwalloc; starttime will be set when producing bwmap from all bursts
            Ptr<Ngpon2FsBwAllocation> bwAlloc = Create<Ngpon2FsBwAllocation> (tcontOlt->GetAllocId(), true, ploamFlag, 0, size2Assign, 0, linkInfo->GetCurrentProfileIndex());
            perBurstInfo->AddOneNewBwAlloc(bwAlloc, tcontOlt);
            allocatedSize += perBurstInfo->GetFinalBurstSize( );
            numScheduledTconts++;
          }
          else
          {
            if(perBurstInfo->FindBwAlloc(tcontOlt)==0)//bwalloc not already present
            {
              //Create the bwalloc
              Ptr<Ngpon2FsBwAllocation> bwAlloc = Create<Ngpon2FsBwAllocation> (tcontOlt->GetAllocId(), true, ploamFlag, 0xFFFF, size2Assign, 0, 0);
              uint32_t orgBurstSize = perBurstInfo->GetFinalBurstSize( );
              perBurstInfo->AddOneNewBwAlloc(bwAlloc, tcontOlt);
              allocatedSize += perBurstInfo->GetFinalBurstSize( ) - orgBurstSize;
              numScheduledTconts++;
            }
            else
            {
              //BwAllocation already exists, add extra allocation to the existing bwAlloc
              Ptr<Ngpon2FsBwAllocation> bwAlloc = perBurstInfo->FindBwAlloc(tcontOlt);
              uint32_t orgBurstSize = perBurstInfo->GetFinalBurstSize( );
              perBurstInfo->AddToExistingBwAlloc(bwAlloc, size2Assign);
              allocatedSize += perBurstInfo->GetFinalBurstSize( ) - orgBurstSize;
              //do not increment numScheduledTconts
            }
          }
          dbaMonitor->MonitorAllocation(m_channelId, tcontOlt->GetAllocId(), size2Assign, allocatedSize);
        }
      }
    }

    tcontOlt = GetNextTcontOlt ( );
    if(CheckAllTcontsServed()) // all T-CONTs had been considered.
    {
      break;
    }
  
  } while((allocatedSize < (usPhyFrameSize - 10))  && (numScheduledTconts<MAX_TCONT_PER_BWMAP));
  //To make sure that starttime in the bwalloc is less than usPhyFrameSize.
  //Otherwise, OLT may not find the corresponding BWMAP for this burst.

  Ptr<Ngpon2FsBwmap> map = m_bursts.ProduceBwmapFromBursts(nowNano, m_extraInLastBwmap, usPhyFrameSize);
  //if(map->GetNumberOfBwAllocation() > 0) map->Print(std::cout);

  if(allocatedSize > usPhyFrameSize)  //update the over-allocation size
  {  
    m_extraInLastBwmap = allocatedSize - usPhyFrameSize;
  } else m_extraInLastBwmap = 0;

  map->SetCreationTime(nowNano);
  m_servedBwmaps.push_back(map);  //used for receiving the corresponding bursts

  FinalizeBwmapProduction();

  return map;
}




const Ptr<Ngpon2FsBwmap>& 
Ngpon2OltDbaEngine::GetBwMap4CurrentBurst (uint64_t time)
{
  NS_LOG_FUNCTION(this);

  uint64_t slotSize = GetFrameSlotSize ( );  //slotSize in nanosecond
  uint64_t rtt = GetRtt();

  while(m_servedBwmaps.size() > 0)
  {
    const Ptr<Ngpon2FsBwmap>& first = m_servedBwmaps.front();
    uint64_t startTime = first->GetCreationTime() + rtt;
    uint64_t endTime = startTime + slotSize;

    NS_ASSERT_MSG((time>startTime), "The corresponding bwmap was deleted too early!!!");

    if(time < endTime) return m_servedBwmaps.front();
    else
    { //first bwmap should be deleted since all of the corresponding bursts have been received (based on time).
      m_servedBwmaps.pop_front();
    }
  }

  NS_ASSERT_MSG(false, "this line should never been run!!!");
  return m_nullBwmap;
}

const Ptr<Ngpon2BurstProfile>& 
Ngpon2OltDbaEngine::GetProfile4BurstFromChannel(uint64_t time, uint16_t onuId)
{
  NS_LOG_FUNCTION(this);

  Ptr<Ngpon2FsBwmap> map = GetBwMap4CurrentBurst (time);
  NS_ASSERT_MSG((map!=0), "There is no corresponding bwmap for this burst!!!");

  uint32_t first = GetIndexOfBurstFirstBwAllocation (map, time);
  if(map->GetNumberOfBwAllocation() == 0) {
    return ((m_device->GetPloamEngine(m_channelId))->GetLinkInfo (onuId))->GetProfileByIndex(0);
  }
  NS_ASSERT_MSG((first < map->GetNumberOfBwAllocation()), "strange index of the corresponding bwallocation!!!");

  const Ptr<Ngpon2FsBwAllocation>& bwAlloc = map->GetBwAllocationByIndex (first);

  uint16_t onuIdFromBwAlloc = ((m_device->GetConnManager( ))->GetTcontById (bwAlloc->GetAllocId() ))->GetOnuId();

  return ((m_device->GetPloamEngine(m_channelId))->GetLinkInfo (onuIdFromBwAlloc))->GetProfileByIndex(bwAlloc->GetBurstProfileIndex());
}

uint32_t 
Ngpon2OltDbaEngine::GetIndexOfBurstFirstBwAllocation (const Ptr<Ngpon2FsBwmap>& bwmap, uint64_t time)
{
  NS_LOG_FUNCTION(this);

  //calculate STARTTIME based on receiving time of the burst
  // (offsetTime * usRate)/(4*1000000000)
	uint64_t offsetSize64 = (time - (bwmap->GetCreationTime ( ) + GetRtt())) * GetUsLinkRate(); //unit:gigabyte [nanosecond]/([byte]/[second])
  uint64_t tmpInt64 = 1000000000L;
	//offsetSize64 = offsetSize64 / (4*tmpInt64); //unit:TQ
  //uint32_t offsetSize = (uint32_t) offsetSize64;  //unit:TQ
  offsetSize64 = offsetSize64 / (16*tmpInt64); //unit:TQ
  uint32_t offsetSize = (uint32_t) offsetSize64;  //unit:TQ 
  // TQ: 2.5Gbps -> 10Gbps , yasunaga

  int num = bwmap->GetNumberOfBwAllocation();
  for(int i=0; i<num; i++)
  {
    uint32_t startTime = (bwmap->GetBwAllocationByIndex(i))->GetStartTime(); //unit:TQ

    //Note that the starttime in BwAlloc starts from the FS header (after the preamble and delimiter). Thus, the burst will arrive before the starttime.
    if((startTime!= 0xFFFF) && offsetSize < startTime ) { return i; }
  }
  if(num == 0) return 0; // for DWA
  
  NS_ASSERT_MSG(false, "this line should never been run!!!");
  return (num+1); //return one impossible value.
}




void 
Ngpon2OltDbaEngine::PrintAllActiveBwmaps (void)
{
  std::list< Ptr<Ngpon2FsBwmap> >::iterator it = m_servedBwmaps.begin();
  std::list< Ptr<Ngpon2FsBwmap> >::iterator end = m_servedBwmaps.end();

  while(it!=end)
  {
    std::cout << std::endl << std::endl;
    (*it)->Print(std::cout);
    std::cout << std::endl << std::endl;
    it++;
  }
}

uint32_t
Ngpon2OltDbaEngine::GetRtt ()
{
  if(m_logicRtt == 0)
  {
    //const Ptr<Ngpon2Channel>& ch =  DynamicCast<Ngpon2Channel, Channel>(m_device->GetChannel (m_channelId));
    const Ptr<Ngpon2Channel>& ch = m_device->GetChannel (m_channelId);
    m_logicRtt = 2 * (ch->GetLogicOneWayDelay ()); //unit:nanosecond
  }
  return m_logicRtt;
}

uint32_t
Ngpon2OltDbaEngine::GetFrameSlotSize ()
{
  if(m_dsFrameSlotSizeInNano == 0)
  {
    m_dsFrameSlotSizeInNano = (m_device->GetNgpon2Phy( ))->GetDsFrameSlotSize ( );  //slotSize in nanosecond
  }
  return m_dsFrameSlotSizeInNano;
}

uint32_t
Ngpon2OltDbaEngine::GetUsLinkRate ()
{
  if(m_usRate==0)
  {
    m_usRate = (m_device->GetNgpon2Phy ( ))->GetUsLinkRate();
  }
  return m_usRate;
}

bool
Ngpon2OltDbaEngine::CheckServedTcont(uint64_t allocId)
{
  return m_bursts.CheckServedTcont(allocId);
}

void
Ngpon2OltDbaEngine::SetServedTcont(uint64_t allocId)
{
  m_bursts.SetServedTcont(allocId);
}




}//namespace ns3
