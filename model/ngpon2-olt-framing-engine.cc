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

#include "ngpon2-olt-framing-engine.h"
#include "ngpon2-olt-net-device.h"

#include "ngpon2-olt-conn-manager.h"
#include "ngpon2-olt-ploam-engine.h"
#include "ngpon2-olt-dba-engine.h"
#include "ngpon2-olt-xgem-engine.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltFramingEngine");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OltFramingEngine);

TypeId 
Ngpon2OltFramingEngine::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OltFramingEngine")
    .SetParent<Ngpon2OltEngine> ()
    .AddConstructor<Ngpon2OltFramingEngine> ()
  ;
  return tid;
}
TypeId 
Ngpon2OltFramingEngine::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OltFramingEngine::Ngpon2OltFramingEngine ()
{
}
Ngpon2OltFramingEngine::~Ngpon2OltFramingEngine ()
{
}




void
Ngpon2OltFramingEngine::ProduceFsDsFrame (Ngpon2FsDsFrame& fsDsFrame)
{
  NS_LOG_FUNCTION(this);

  Ngpon2FsDsHeader& header = fsDsFrame.GetHeader ();

  //PLOAM messages
  std::list< Ptr<Ngpon2FsPloam> >& ploams = (m_device->GetPloamEngine(m_channelId))->GetPloamsForTransmit( );
  std::list< Ptr<Ngpon2FsPloam> >::iterator it;
  it = ploams.begin();
  while(it!=ploams.end())
  {
    header.AddPloam (*it);
    it++;
  }

  //BWmap
  header.SetBwmap ((m_device->GetDbaEngine(m_channelId))->GenerateBwMap ());

  //produce a list of xgem frames
  uint32_t payloadLen = (m_device->GetNgpon2Phy( ))->GetFsDsFrameSize ( ) - header.GetSerializedSize();
  (m_device->GetXgemEngine(m_channelId))->GenerateFramesToTransmit(fsDsFrame.GetUnicastXgemFrames(), fsDsFrame.GetBroadcastXgemFrames(), fsDsFrame.GetBitmap(), payloadLen); 

  return;
}

void 
Ngpon2OltFramingEngine::ParseFsUpstreamBurst (Ngpon2FsUsBurst& burst)
{
  NS_LOG_FUNCTION(this);
  uint64_t nowNano = Simulator::Now().GetNanoSeconds();

  //get header information
  Ngpon2FsUsHeader& header = burst.GetHeader();
  uint16_t onuId = header.GetOnuId();
  bool ploamAtOnu = header.GetPloamQueueStatus ();
  bool dgStatus = header.GetDgFlag ();

  //find the corresponding Ngpon2LinkInfo of this ONU and store the new information.
  const Ptr<Ngpon2OltPloamEngine>& ploamEngine = m_device->GetPloamEngine(m_channelId);
  const Ptr<Ngpon2LinkInfo>& linkInfo = ploamEngine->GetLinkInfo (onuId);
  linkInfo->SetPloamExistAtOnu4OLT(ploamAtOnu);
  linkInfo->SetDyingGasp(dgStatus);


  //find the BWmap in which this burst was scheduled
  const Ptr<Ngpon2OltDbaEngine>& dbaEngine = m_device->GetDbaEngine (m_channelId);
  Ptr<Ngpon2FsBwmap> bwmap = dbaEngine->GetBwMap4CurrentBurst (nowNano);
  NS_ASSERT_MSG((bwmap!=0), "Cannot find the corresponding Bwmap of this upstream burst.");


  if(bwmap->GetNumberOfBwAllocation() == 0 && burst.GetUsAllocationCount () == 0) // for DWA
  {
    const Ptr<Ngpon2FsPloam>& ploam = header.GetPloam ();
    if(ploam != 0) {
      ploamEngine->ReceivePloamMessage (ploam, onuId);
    }
  }
  else
  {
    //find whether there is PLOAM in the header based on the BWmap stored at the OLT side and process if exists
    uint32_t first = dbaEngine->GetIndexOfBurstFirstBwAllocation (bwmap, nowNano);
    NS_ASSERT_MSG((first<bwmap->GetNumberOfBwAllocation ( )), "The index is out of range!!!");

    const Ptr<Ngpon2FsBwAllocation>& firstBwAlloc = bwmap->GetBwAllocationByIndex(first);
    if(firstBwAlloc->GetPloamuFlag())
    {
      const Ptr<Ngpon2FsPloam>& ploam = header.GetPloam ();
      if(ploam != 0) {
        ploamEngine->ReceivePloamMessage (ploam, onuId);
      }
    }

    //process multiple upstream allocations (for multiple T-CONTs) in the burst.
    //call DBA engine to process queue status report and call XGEM engine to process the payloads.
    const Ptr<Ngpon2OltConnManager>& connManager = m_device->GetConnManager ( );
    const Ptr<Ngpon2OltXgemEngine>& xgemEngine = m_device->GetXgemEngine (m_channelId);

    int num = burst.GetUsAllocationCount ();
    for(int i=first, j=0; j<num; i++, j++)
    {
      const Ptr<Ngpon2FsBwAllocation>& bwAlloc = bwmap->GetBwAllocationByIndex(i);
      const Ptr<Ngpon2FsUsAllocation>& alloc = burst.GetUsAllocationByIndex(j);

      uint16_t allocId = bwAlloc->GetAllocId ( );
      const Ptr<Ngpon2TcontOlt>& tcontOlt = connManager->GetTcontById(allocId);
      NS_ASSERT_MSG(((tcontOlt!=0) && (tcontOlt->GetOnuId()==onuId)), "Cannot find the corresponding Bwmap of this upstream burst.");

      //queue status report
      if(bwAlloc->GetDbruFlag ()) dbaEngine->ReceiveStatusReport(alloc->GetDbru(), onuId, allocId);

      //xgem frames
      xgemEngine->ProcessXgemFramesFromLowerLayer (alloc->GetXgemFrames ( ), onuId, allocId);
    }
  }

  return;
}




}//namespace ns3
