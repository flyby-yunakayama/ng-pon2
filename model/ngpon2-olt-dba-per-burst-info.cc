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
#include <math.h>

#include "ns3/log.h"

#include "ngpon2-olt-dba-per-burst-info.h"
#include "ngpon2-fs-ploam.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltDbaPerBurstInfo");

namespace ns3{

std::stack<void*> Ngpon2OltDbaPerBurstInfo::m_pool;   //initialize one empty list;
bool Ngpon2OltDbaPerBurstInfo::m_poolEnabled = true;

Ngpon2OltDbaPerBurstInfo::Ngpon2OltDbaPerBurstInfo () 
  : m_onuId(0), m_gapPhyOverhead(0), 
  m_fec(false), m_ploamExist(false),
  m_dataBlockSize(0), m_fecBlockSize(0),
  m_headerTrailerDataSize(0), m_finalBurstSize(0)
{
}
Ngpon2OltDbaPerBurstInfo::~Ngpon2OltDbaPerBurstInfo ()
{
}




void 
Ngpon2OltDbaPerBurstInfo::Initialize(uint16_t onuId, bool ploam, const Ptr<Ngpon2BurstProfile>& profile, uint16_t guardTime, uint16_t dataBlockSize, uint16_t fecBlockSize)
{
  NS_LOG_FUNCTION(this);

  m_onuId = onuId;

  //m_gapPhyOverhead = guardTime + (profile->GetPreambleLen () + profile->GetDelimiterLen ()) / 4;  //unit:TQ
  m_gapPhyOverhead = guardTime + 
		ceil((float)profile->GetPreambleLen () / 16 + 
			(float)profile->GetDelimiterLen () / 16);  //unit:TQ;
  //TQ: 2.5Gbps -> 10Gbps, yasunaga 

  m_fec = profile->GetFec();
  m_ploamExist = ploam;
  //m_dataBlockSize = dataBlockSize / 4; //unit:TQ
  m_dataBlockSize = dataBlockSize; //unit:byte
  //m_fecBlockSize = fecBlockSize / 4; //unit:TQ
  m_fecBlockSize = fecBlockSize; //unit:byte
  //TQ: 2.5Gpbs -> 10Gbps, yasunaga

  //FsUsBurstHeader: one word; trailer: one word
  //m_headerTrailerDataSize = FS_USBURST_HEADERTRAILER_INWORD; 
  m_headerTrailerDataSize = ceil((float)FS_USBURST_HEADERTRAILER_INWORD / 4); //unit: TQ
  // TQ: 2.5Gbps -> 10Gbps, yasunaga 20160223

  //if(ploam) m_headerTrailerDataSize = m_headerTrailerDataSize + Ngpon2FsPloam::NGPON2_FS_PLOAM_LENGTH / 4; //unit:TQ
  if(ploam) m_headerTrailerDataSize = 
		m_headerTrailerDataSize  + Ngpon2FsPloam::NGPON2_FS_PLOAM_LENGTH / 16; //unit:TQ
  //TQ: 2.5Gbps -> 10Gbps, yasunaga

  UpdateFinalBurstSize();

  m_bwAllocs.clear();
  m_tcontOlts.clear();
}

void 
Ngpon2OltDbaPerBurstInfo::AddOneNewBwAlloc(const Ptr<Ngpon2FsBwAllocation>& bwAlloc, const Ptr<Ngpon2TcontOlt>& tcontOlt)
{
  NS_LOG_FUNCTION(this);

  m_bwAllocs.push_back(bwAlloc);
  m_tcontOlts.push_back(tcontOlt);

  uint32_t grantSize = bwAlloc->GetGrantSize ();
  m_headerTrailerDataSize += grantSize; //unit: TQ
  
  UpdateFinalBurstSize();
}

void 
Ngpon2OltDbaPerBurstInfo::UpdateFinalBurstSize()
{
  NS_LOG_FUNCTION(this);

  if(m_fec)
  {
    uint32_t burstSize, tmp; //unit:byte

    tmp = m_headerTrailerDataSize % m_dataBlockSize; //unit: byte
  
    /**OLT should try to make the fs burst size according to FEC block size. 
     * In case the length of allocated burst is not a multiple of m_dataBlockSize, 
     * ONU can carry out FEC in which the last FEC block is a shortened one (data + parity bits).  */
    //if(tmp==0) burstSize = (m_headerTrailerDataSize / m_dataBlockSize) * m_fecBlockSize;
    //else burstSize = (m_headerTrailerDataSize / m_dataBlockSize) * m_fecBlockSize + tmp + (m_fecBlockSize - m_dataBlockSize);
    if(tmp==0) burstSize = (m_headerTrailerDataSize * 16 / m_dataBlockSize) * m_fecBlockSize;
    else burstSize = (m_headerTrailerDataSize * 16 / m_dataBlockSize) * m_fecBlockSize + tmp + (m_fecBlockSize - m_dataBlockSize);
	// TQ: 2.5Gbps -> 10Gbps, yasunaga 20160223
    
    //m_finalBurstSize = burstSize + m_gapPhyOverhead;
    m_finalBurstSize = ceil((float)burstSize / 16) + m_gapPhyOverhead;
	// TQ: 2.5Gbps -> 10Gbps, yasunaga 20160223
  }
  else
  {
    m_finalBurstSize = m_headerTrailerDataSize + m_gapPhyOverhead;
  }
}

void 
Ngpon2OltDbaPerBurstInfo::PutAllBwAllocIntoBwmap(const Ptr<Ngpon2FsBwmap>& map, uint16_t startTime, uint64_t now)
{
  NS_LOG_FUNCTION(this);

  int num = m_bwAllocs.size();
  for(int i=0; i<num; i++)
  {
    const Ptr<Ngpon2FsBwAllocation>& bwAlloc = m_bwAllocs[i];
    if(i==0) bwAlloc->SetStartTime(startTime);
    map->AddOneBwAllocation (bwAlloc);
    m_tcontOlts[i]->AddNewBwAllocation2ServiceHistory(bwAlloc, now);
  }
}

void
Ngpon2OltDbaPerBurstInfo::AddToExistingBwAlloc(Ptr<Ngpon2FsBwAllocation> bwAlloc, uint32_t extraGrantSize)
{
  uint32_t origGrantSize = bwAlloc->GetGrantSize ();
  bwAlloc->SetGrantSize(origGrantSize + extraGrantSize);
  m_headerTrailerDataSize += extraGrantSize;

  UpdateFinalBurstSize();
}

Ptr<Ngpon2FsBwAllocation>
Ngpon2OltDbaPerBurstInfo::FindBwAlloc(Ptr<Ngpon2TcontOlt> tcontOlt)
{
 std::deque<Ptr<Ngpon2FsBwAllocation> >::iterator  it;

 for (it=m_bwAllocs.begin(); it!=m_bwAllocs.end(); it++)
 {
    if((*it)->GetAllocId() == tcontOlt->GetAllocId())
      return *it;
  }
 return 0;

}




void* 
Ngpon2OltDbaPerBurstInfo::operator new(size_t size) throw(const char*)
{
  void *p;
  if(m_poolEnabled == true && (!m_pool.empty()))
  {
    p = m_pool.top();
    m_pool.pop();  
    NS_LOG_INFO("allocated Ngpon2OltDbaPerBurstInfo through the pool!!!");
  }
  else
  {
    p = malloc(size);
    if (!p) throw "cannot allocate more memory from the system!!!";
    NS_LOG_INFO("allocated Ngpon2OltDbaPerBurstInfo through malloc!!!");
  }
  return p;
}

void 
Ngpon2OltDbaPerBurstInfo::operator delete(void *p)
{
  if(m_poolEnabled == true)
  {
    m_pool.push(p);
  }
  else free(p);
}

void 
Ngpon2OltDbaPerBurstInfo::DisablePoolAllocation()
{
  void *p;

  m_poolEnabled = false;

  while (!m_pool.empty())
  {
    p = m_pool.top();
    free(p);
    m_pool.pop();
  }
}




}//namespace ns3
