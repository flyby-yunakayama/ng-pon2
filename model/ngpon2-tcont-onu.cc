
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

#include "ns3/simulator.h"
#include "ns3/nstime.h"
#include "ns3/object.h"
#include "ns3/ptr.h"
#include "ns3/log.h"

#include "ngpon2-net-device.h"

#include "ngpon2-tcont-onu.h"
#include "ngpon2-connection-sender.h"

#include "ngpon2-onu-us-scheduler.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2TcontOnu");

namespace ns3 {

NS_OBJECT_ENSURE_REGISTERED (Ngpon2TcontOnu);

TypeId 
Ngpon2TcontOnu::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2TcontOnu")
    .SetParent<Ngpon2Tcont> ()
    .AddConstructor<Ngpon2TcontOnu> ()
  ;
  return tid;
}

TypeId 
Ngpon2TcontOnu::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2TcontOnu::Ngpon2TcontOnu (): Ngpon2Tcont (), m_connections(0), m_usScheduler(0)
{
}
Ngpon2TcontOnu::~Ngpon2TcontOnu ()
{
}




Ptr<Ngpon2FsDbru> 
Ngpon2TcontOnu::PrepareBufOccupancyReport ( )
{
  NS_LOG_FUNCTION(this);

  uint64_t nanoNow = Simulator::Now().GetNanoSeconds();
  uint32_t bufOccupancy = 0; //unit:TQ

  int num = GetConnNumber();
  for(int i=0; i<num; i++)
  {
    Ptr<Ngpon2ConnectionSender> conn = GetConnByIndex(i);
    //bufOccupancy = bufOccupancy + conn->GetBufOccupancy4Scheduling ();
    bufOccupancy = bufOccupancy+ ceil((float)conn->GetBufOccupancy4Scheduling ()/4);
    //TQ: 2.5Gbps -> 10Gbps, yasunaga 
  }

  Ptr<Ngpon2FsDbru> dbr = Create<Ngpon2FsDbru> ();
  dbr->SetBufOcc (bufOccupancy);
  dbr->CalculateCrc ();

  dbr->SetCreateTime(nanoNow);
  AddNewBufOccupancyReport(dbr);

  int64_t timeTh = nanoNow - Ngpon2NetDevice::HISTORY_2_MAINTAIN;
  if(timeTh > 0) ClearOldBufOccupancyReports (timeTh);

  return dbr;
}

void 
Ngpon2TcontOnu::ReceiveBwAllocation (const Ptr<Ngpon2FsBwAllocation>& allocation, uint64_t time)
{
  NS_LOG_FUNCTION(this);

  allocation->SetReceiveTime(time);
  AddNewBwAllocation (allocation);

  int64_t timeTh = time - Ngpon2NetDevice::HISTORY_2_MAINTAIN;
  if(timeTh > 0) ClearOldBandwidthAllocations(timeTh);

  return;
}

void 
Ngpon2TcontOnu::AddOneConnection (const Ptr<Ngpon2ConnectionSender>& conn)
{
  m_connections.push_back(conn);
}

void 
Ngpon2TcontOnu::ClearOldBufOccupancyReports (uint64_t time)
{
  NS_LOG_FUNCTION(this);

  while(m_bufOccupancyReports.size() > 0)
  {
    const Ptr<Ngpon2FsDbru>& dbru = m_bufOccupancyReports.front();
    if(dbru->GetCreateTime() < time) m_bufOccupancyReports.pop_front();
    else break;
  }

  return;
}

void 
Ngpon2TcontOnu::ClearOldBandwidthAllocations (uint64_t time)
{
  NS_LOG_FUNCTION(this);

  while(m_bwAllocations.size() > 0)
  {
    const Ptr<Ngpon2FsBwAllocation>& bwAlloc = m_bwAllocations.front();
    if(bwAlloc->GetReceiveTime () < time) m_bwAllocations.pop_front();
    else break;
  }

  return;
}

const Ptr<Ngpon2OnuUsScheduler>& 
Ngpon2TcontOnu::GetOnuUsScheduler ( ) const
{
  NS_ASSERT_MSG((m_usScheduler!=0), "Upstream scheduler is not set for this ALLOC-ID!!!");
  return m_usScheduler;
}
void 
Ngpon2TcontOnu::SetOnuUsScheduler (const Ptr<Ngpon2OnuUsScheduler>& usScheduler)
{
  m_usScheduler = usScheduler;
}

}; // namespace ns3
