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
#include "ns3/simulator.h"

#include "ngpon2-onu-dba-engine.h"
#include "ngpon2-onu-net-device.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OnuDbaEngine");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OnuDbaEngine);

TypeId 
Ngpon2OnuDbaEngine::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OnuDbaEngine")
    .SetParent<Ngpon2OnuEngine> ()
    .AddConstructor<Ngpon2OnuDbaEngine> ()
  ;
  return tid;
}
TypeId
Ngpon2OnuDbaEngine::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OnuDbaEngine::Ngpon2OnuDbaEngine ()
{
}
Ngpon2OnuDbaEngine::~Ngpon2OnuDbaEngine ()
{
}




Ptr<Ngpon2FsDbru> 
Ngpon2OnuDbaEngine::GenerateStatusReport (uint16_t allocId)
{
  NS_LOG_FUNCTION(this);

  return ((m_device->GetConnManager())->GetTcontById(allocId))->PrepareBufOccupancyReport ( );
}

void 
Ngpon2OnuDbaEngine::ProcessBwMap (const Ptr<Ngpon2FsBwmap>& bwmap)
{
  NS_LOG_FUNCTION(this);
  uint64_t nowNano = Simulator::Now().GetNanoSeconds();

  const Ptr<Ngpon2OnuConnManager>& connManager = m_device->GetConnManager();
  const Ptr<Ngpon2Phy>& commonPhy = m_device->GetNgpon2Phy();
  const Ptr<Ngpon2LinkInfo>& linkInfo = (m_device->GetPloamEngine())->GetLinkInfo ();
  const Ptr<Ngpon2OnuDbaMonitor>& dbaMonitor = m_device->GetDbaMonitor();

  uint16_t bwMapSize = bwmap->GetNumberOfBwAllocation ( );
  for(int i=0; i<bwMapSize; i++)
  {
    const Ptr<Ngpon2FsBwAllocation>& bwAlloc = bwmap->GetBwAllocationByIndex(i);
    uint32_t startTime = bwAlloc->GetStartTime();
    uint16_t allocId = bwAlloc->GetAllocId();

    const Ptr<Ngpon2TcontOnu>& tcontOnu = connManager->GetTcontById(allocId);
    if(tcontOnu!=0)
    {
      tcontOnu->ReceiveBwAllocation (bwAlloc, nowNano);
      dbaMonitor->MonitorBwAllocation (bwAlloc);

      if(startTime!=0xFFFF) //one upstream burst should be scheduled for this ONU now.
      {
        //NS_ASSERT_MSG((startTime<commonPhy->GetUsPhyFrameSizeInWord()), "StartTime is unreasonably large!!!");
        NS_ASSERT_MSG((startTime<commonPhy->GetUsPhyFrameSizeInTQ()), "StartTime is unreasonably large!!!");
				//TQ: 2.5Gbps -> 10Gbps, yasunaga

        uint16_t burstIndex = bwAlloc->GetBurstProfileIndex ();
        const Ptr<Ngpon2BurstProfile>& profile = linkInfo->GetProfileByIndex (burstIndex);
        NS_ASSERT_MSG((profile!=0), "the corresponding burst profile cannot be found!!!");

        //start_time doesn't consider preamble and delimiter, and its unit is word
        uint64_t tmpLen = profile->GetPreambleLen () + profile->GetDelimiterLen (); // unit: byte
        //tmpLen = startTime * 4 - tmpLen; //starttime is the time of transmitting fsusheader
        tmpLen = startTime * 16 - tmpLen; // unit: byte //starttime is the time of transmitting fsusheader
        //TQ: 2.5Gbps -> 10Gbps, yasunaga

        //uint64_t waitTime = 2*linkInfo->GetEqualizeDelay();  //different propagation delay.
        uint64_t waitTime = linkInfo->GetEqualizeDelay();  
        // G.989.3 states that txTime = RspTimei + EqDi + startTime - (PSBu length)

        uint64_t txTime = waitTime + (tmpLen * 1000000000L) / commonPhy->GetUsLinkRate();
        //NS_ASSERT_MSG((txTime<125000), "the scheduled txTime is unreasonably long!!!");
        // When EqualizeDelay is large, txTime can be more than 125000ns.
        // (yasunaga 2015/12/30)

        Simulator::Schedule (NanoSeconds(txTime), &Ngpon2OnuNetDevice::ProduceAndTransmitUsBurst, m_device, bwmap, i);
      }
    }
  }
}




}//namespace ns3
