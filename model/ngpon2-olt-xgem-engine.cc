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

#include "ns3/simulator.h"
#include "ns3/log.h"

#include "ngpon2-olt-xgem-engine.h"
#include "ngpon2-xgem-routines.h"

#include "ngpon2-olt-net-device.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltXgemEngine");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OltXgemEngine);

TypeId 
Ngpon2OltXgemEngine::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OltXgemEngine")
    .SetParent<Ngpon2OltEngine> ()
    .AddConstructor<Ngpon2OltXgemEngine> ()
  ;
  return tid;
}
TypeId 
Ngpon2OltXgemEngine::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OltXgemEngine::Ngpon2OltXgemEngine ()
{
}
Ngpon2OltXgemEngine::~Ngpon2OltXgemEngine ()
{
}




void
Ngpon2OltXgemEngine::GenerateFramesToTransmit(std::vector<Ptr<Ngpon2XgemFrame> >& xgemFrames, std::vector<Ptr<Ngpon2XgemFrame> >& broadcastXgemFrames, std::vector<uint8_t>& bitmap4Onus, uint32_t payloadLength)
{
  NS_LOG_FUNCTION(this);

  const Ptr<Ngpon2OltDsScheduler>& scheduler = m_device->GetDsScheduler(m_channelId);
  const Ptr<Ngpon2OltPloamEngine>& ploamEngine = m_device->GetPloamEngine (m_channelId);
  
  scheduler->Prepare2ProduceDsFrame ( );

  uint32_t currentPayloadSize = 0;
  while(currentPayloadSize < payloadLength)
  {
    uint32_t availableSize = payloadLength - currentPayloadSize;
    if(availableSize==4)  //create a short idle xgem frame
    {
      xgemFrames.push_back(Ngpon2XgemRoutines::CreateShortIdleXgemFrame ( ));
      return;
    }
    else if(availableSize<16)
    {
      xgemFrames.push_back(Ngpon2XgemRoutines::CreateIdleXgemFrame (availableSize));
      return;
    }
    else //SDUs (if exist) will be encapsulated.
    {
      uint32_t amountToServe;
      const Ptr<Ngpon2ConnectionSender>& conn = scheduler->SelectConnToServe (&amountToServe);

      if(conn==0)  //OLT has no data send. Fill with idle XGEM frames
      {
        while(availableSize>0)
        {
          if(availableSize > Ngpon2XgemRoutines::NGPON2_XGEM_FRAME_MAXLEN)
          {
            xgemFrames.push_back(Ngpon2XgemRoutines::CreateIdleXgemFrame (Ngpon2XgemRoutines::NGPON2_XGEM_FRAME_MAXLEN));
            availableSize = availableSize - Ngpon2XgemRoutines::NGPON2_XGEM_FRAME_MAXLEN;
          } 
          else if(availableSize==4)
          {
            xgemFrames.push_back(Ngpon2XgemRoutines::CreateShortIdleXgemFrame ( ));
            return;
          }
          else
          {
            xgemFrames.push_back(Ngpon2XgemRoutines::CreateIdleXgemFrame (availableSize));
            return;
          }
        }
        return;
      }
      else //OLT has data to send. Generate XGEM frames with upper layer data
      {
        bool doSegmentation = false;
        //if it is the last connection to be served, doSegmentation is enabled
        if(amountToServe > (payloadLength - currentPayloadSize))
        {
          amountToServe = (payloadLength - currentPayloadSize);
          doSegmentation = true;
        }

        Ptr<Ngpon2XgemFrame> frame;
        do
        {
          if(conn->IsBroadcast())
          {
            frame = Ngpon2XgemRoutines::GenerateXgemFrame (m_device, conn, amountToServe, 0, 0, doSegmentation);
          }
          else
          {
            const Ptr<Ngpon2LinkInfo>& linkInfo = ploamEngine->GetLinkInfo(conn->GetOnuId());
            frame = Ngpon2XgemRoutines::GenerateXgemFrame (m_device, conn, amountToServe, 
                                       linkInfo->GetCurrentUsKey(), linkInfo->GetCurrentUsKeyIndex(), doSegmentation);
          }

          if(frame!=0)
          {
            if(conn->IsBroadcast()) broadcastXgemFrames.push_back(frame);
            else 
            {
              bitmap4Onus[conn->GetOnuId()] = 1;
              xgemFrames.push_back(frame);
            }

              const Ptr<Ngpon2OltTrafficMonitor>& trafficMonitor = m_device->GetTrafficMonitor();
              if(trafficMonitor->GetMonitorFlag()) trafficMonitor->MonitorDlTxXgem (conn->GetXgemPort (), conn->GetOnuId (), frame->GetSerializedSize());

            currentPayloadSize += frame->GetSerializedSize();
            amountToServe -= frame->GetSerializedSize();

            ///////////////////////////////update the statistics
            (m_device->GetStatistics()).m_passToNgpon2Bytes += (frame->GetXgemHeader()).GetPli();
            (m_device->GetStatistics()).m_passToChannelBytes[m_channelId] += (frame->GetXgemHeader()).GetPli();
          }
        } while(amountToServe>=16 && frame!=0);
      }
    }
  }  //end of while

  return;
}




void 
Ngpon2OltXgemEngine::ProcessXgemFramesFromLowerLayer (std::vector<Ptr<Ngpon2XgemFrame> >& frames, uint16_t onuId, uint16_t allocId)
{
  NS_LOG_FUNCTION(this);

  //Get the engines necessary for processing these Xgem frames
  const Ptr<Ngpon2OltConnManager>& connManager = m_device->GetConnManager ( );

  //const Ptr<Ngpon2LinkInfo>& linkInfo = (m_device->GetPloamEngine ( ))->GetLinkInfo(onuId);
  //used to get key for decryption

  const Ptr<Ngpon2TcontOlt>& tcontOlt = connManager->GetTcontById(allocId);
  NS_ASSERT_MSG((tcontOlt!=0), "Cannot find the corresponding T-CONT at OLT-side!!!");

  std::vector<Ptr<Ngpon2XgemFrame> >::iterator it, end;
  it = frames.begin();
  end = frames.end();
  for(;it!=end; it++)
  {  
    Ngpon2XgemFrame::Ngpon2XgemFrameType type = (*it)->GetType();
    if(type ==  Ngpon2XgemFrame::NGPON2_XGEM_FRAME_WITH_DATA) //For idle XGEM frame, do nothing
    {
      Ngpon2XgemHeader& xgemHeader = (*it)->GetXgemHeader();
      const Ptr<Packet>& payload = (*it)->GetData();
      NS_ASSERT_MSG((payload->GetSize() > 0), "Data length should not be zero!!!");

      //const Ptr<Ngpon2Key>& key = linkInfo->GetUsKeyByIndex (xgemHeader.GetKeyIndex());
      //carry out decryption if needed.
 
      Ptr<Packet> sdu = tcontOlt->GetPacket4Reassemble();
      if(sdu!=0) { sdu->AddAtEnd(payload); }
      else { sdu = payload; }

      if(xgemHeader.GetLastFragmentFlag()==0) //save back for further reassemble
      {
        tcontOlt->SetPacket4Reassemble (sdu);
      }
      else  //send to upper layer
      {
        uint16_t portId = xgemHeader.GetXgemPortId ();
        if(portId == onuId) { m_device->GetOmciEngine(m_channelId)->ReceiveOmciPacket(sdu); } //send to OMCI
        else //send to upper layers
        {
          const Ptr<Ngpon2OltTrafficMonitor>& trafficMonitor = m_device->GetTrafficMonitor();
          if(trafficMonitor->GetMonitorFlag()) trafficMonitor->MonitorUlRxSdu (m_channelId, allocId, onuId, sdu->GetSize());
          m_device->SendSduToUpperLayer (sdu);
        }
      } //end for fragmentation state
    } //end for frame with data
  } //end for the loop

  return;
}




}//namespace ns3
