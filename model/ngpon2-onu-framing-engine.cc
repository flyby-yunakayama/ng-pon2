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

#include "ngpon2-onu-framing-engine.h"
#include "ngpon2-onu-net-device.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OnuFramingEngine");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OnuFramingEngine);

TypeId 
Ngpon2OnuFramingEngine::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OnuFramingEngine")
    .SetParent<Ngpon2OnuEngine> ()
    .AddConstructor<Ngpon2OnuFramingEngine> ()
  ;
  return tid;
}
TypeId
Ngpon2OnuFramingEngine::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OnuFramingEngine::Ngpon2OnuFramingEngine ()
{
}
Ngpon2OnuFramingEngine::~Ngpon2OnuFramingEngine ()
{
}




void
Ngpon2OnuFramingEngine::ParseFsDownstreamFrame (Ngpon2FsDsFrame& frame)
{
  NS_LOG_FUNCTION(this);

  Ngpon2FsDsHeader& fsDsHeader = frame.GetHeader();

  //processing BWmap
  const Ptr<Ngpon2OnuDbaEngine>& dbaEngine = m_device->GetDbaEngine ( );
  dbaEngine->ProcessBwMap(fsDsHeader.GetBwmap( ));

  //processing Ploam messages
  const Ptr<Ngpon2OnuPloamEngine>& ploamEngine = m_device->GetPloamEngine ( );
  int num = fsDsHeader.GetPloamCount ();
  for(int i=0; i<num; i++) ploamEngine->ReceivePloamMessage(fsDsHeader.GetPloamByIndex(i));

  //processing all XGEM frames
  const Ptr<Ngpon2OnuXgemEngine>& xgemEngine = m_device->GetXgemEngine ( );

  //broadcast traffics
  if(frame.GetNBroadcastXgemFrames() > 0)
  {
    xgemEngine->ProcessXgemFramesFromLowerLayer(frame.GetBroadcastXgemFrames());
  }

  //unicast traffics
  std::vector<uint8_t>& bitmap = frame.GetBitmap ();
  if(bitmap[m_device->GetOnuId()] != 0)
  {
    xgemEngine->ProcessXgemFramesFromLowerLayer(frame.GetUnicastXgemFrames());
  }
}

void 
Ngpon2OnuFramingEngine::ProduceFsUsBurst (Ngpon2FsUsBurst& usBurst, const Ptr<Ngpon2FsBwmap>& map, uint16_t first)
{
  NS_LOG_FUNCTION(this);

  const Ptr<Ngpon2LinkInfo>& linkInfo = (m_device->GetPloamEngine())->GetLinkInfo ();
  Ptr<Ngpon2FsBwAllocation> bwAlloc = map->GetBwAllocationByIndex(first);

  //fill Ngpon2FsUsHeader
  Ngpon2FsUsHeader& fsHeader = usBurst.GetHeader();
  fsHeader.SetOnuId(m_device->GetOnuId());
  fsHeader.SetDgFlag(linkInfo->GetDyingGasp());
  if(bwAlloc->GetPloamuFlag() && linkInfo->HasPloam2Transmit4ONU())
  {
    fsHeader.SetPloam(linkInfo->GetPloam2Transmit());
  }
  fsHeader.SetPloamQueueStatus(linkInfo->HasPloam2Transmit4ONU());
  fsHeader.CalculateHec ();

  //fill payloads
  const Ptr<Ngpon2OnuDbaEngine>& dbaEngine = m_device->GetDbaEngine();
  const Ptr<Ngpon2OnuXgemEngine>& xgemEngine = m_device->GetXgemEngine();


  int i = first;
  int num = map->GetNumberOfBwAllocation();
  do
  {
    int allocSize = bwAlloc->GetGrantSize (); //unit:TQ
    uint16_t allocId = bwAlloc->GetAllocId ();
    if(allocSize > 0)
    {
      Ptr<Ngpon2FsUsAllocation> allocation = Create<Ngpon2FsUsAllocation>();
      usBurst.AddUsAllocation(allocation);
      if(bwAlloc->GetDbruFlag ())  //buffer occupancy report issue
      {
        Ptr<Ngpon2FsDbru> dbr = dbaEngine->GenerateStatusReport (allocId);
        allocation->SetDbru(dbr); 
        allocSize = allocSize - 1;
      }

      //Generate XGEM Frames to be transmitted and put them into UsAllocation
      //xgemEngine->GenerateFramesToTransmit(allocation->GetXgemFrames(), allocSize*4, allocId);
      xgemEngine->GenerateFramesToTransmit(allocation->GetXgemFrames(), allocSize*16, allocId);
			// TQ: 2.5Gbps -> 10Gbps, yasunaga
    }

    i++;
    if(i<num) { bwAlloc = map->GetBwAllocationByIndex(i); }
  } while(bwAlloc->GetStartTime()==0xFFFF && i<num);

  //calculate and fill trailer;
  usBurst.CalculateTrailer ();
}




}//namespace ns3
