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

#include "ngpon2-onu-xgem-engine.h"
#include "ngpon2-onu-net-device.h"

#include "ngpon2-onu-us-scheduler.h"
#include "ngpon2-xgem-routines.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OnuXgemEngine");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OnuXgemEngine);

TypeId 
Ngpon2OnuXgemEngine::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OnuXgemEngine")
    .SetParent<Ngpon2OnuEngine> ()
    .AddConstructor<Ngpon2OnuXgemEngine> ()
  ;
  return tid;
}
TypeId 
Ngpon2OnuXgemEngine::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OnuXgemEngine::Ngpon2OnuXgemEngine ()
{
}
Ngpon2OnuXgemEngine::~Ngpon2OnuXgemEngine ()
{
}




void
Ngpon2OnuXgemEngine::GenerateFramesToTransmit(std::vector<Ptr<Ngpon2XgemFrame> >& xgemFrames, uint32_t payloadLength, uint16_t allocId)
{
  NS_LOG_FUNCTION(this);

  Ptr<Ngpon2ConnectionSender> conn;

  const Ptr<Ngpon2OnuConnManager>& connManager = m_device->GetConnManager ( );
  const Ptr<Ngpon2TcontOnu>& tcontOnu = connManager->GetTcontById (allocId);
  const Ptr<Ngpon2OnuUsScheduler>& scheduler = tcontOnu->GetOnuUsScheduler();
  const Ptr<Ngpon2LinkInfo>& linkInfo = (m_device->GetPloamEngine ( ))->GetLinkInfo();

  uint32_t currentPayloadSize, availableSize;
  currentPayloadSize = 0;
  while(currentPayloadSize < payloadLength)
  {
    availableSize = payloadLength - currentPayloadSize;
    if(availableSize==4)  //create a short idle xgem frame
    {
      xgemFrames.push_back(Ngpon2XgemRoutines::CreateShortIdleXgemFrame ( ));
      return;
    }
    else if(availableSize<16) //create one idle xgem frame
    {
      xgemFrames.push_back(Ngpon2XgemRoutines::CreateIdleXgemFrame(availableSize));
      return;
    }
    else //SDUs (if exist) will be encapsulated.
    {
      uint32_t amountToServe;
      conn = scheduler->SelectConnToServe (&amountToServe, payloadLength, currentPayloadSize);
      if(conn==0)  //this T-CONT has no data send. fill with idle XGEM frames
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
      else
      {
        bool doSegmentation = false;
        if(amountToServe > (payloadLength - currentPayloadSize)) 
        {
          //the last connection to be served, segmentation will be carried out if it is necessary
          amountToServe = (payloadLength - currentPayloadSize);
          doSegmentation = true;
        }


        Ptr<Ngpon2XgemFrame> frame;
        do
        {
          frame = Ngpon2XgemRoutines::GenerateXgemFrame (m_device, conn, amountToServe, 
                                       linkInfo->GetCurrentUsKey(), linkInfo->GetCurrentUsKeyIndex(), doSegmentation);
          if(frame!=0)
          {
            xgemFrames.push_back(frame);
            currentPayloadSize += frame->GetSerializedSize();
            amountToServe -= frame->GetSerializedSize();

            ///////////////////////////////update statistics
            (m_device->GetStatistics()).m_passToNgpon2Bytes += (frame->GetXgemHeader()).GetPli();
          }
        } while(amountToServe>=16 && frame!=0);
      }
    }
  }  //end of while 

  return;
}

void 
Ngpon2OnuXgemEngine::ProcessXgemFramesFromLowerLayer (std::vector<Ptr<Ngpon2XgemFrame> >& frames)
{
  NS_LOG_FUNCTION(this);


  const Ptr<Ngpon2OnuConnManager>& connManager = m_device->GetConnManager ( );
  //const Ptr<Ngpon2LinkInfo>& linkInfo = (m_device->GetPloamEngine ( ))->GetLinkInfo();
  //used to find the key for decryption


  std::vector<Ptr<Ngpon2XgemFrame> >::iterator it, end;
  it = frames.begin();
  end = frames.end();
  for(;it!=end; it++)
  {
    Ngpon2XgemFrame::Ngpon2XgemFrameType type = (*it)->GetType();
    if(type ==  Ngpon2XgemFrame::NGPON2_XGEM_FRAME_WITH_DATA) //For idle XGEM frame, do nothing
    {
      Ngpon2XgemHeader& xgemHeader = (*it)->GetXgemHeader();
      uint16_t portId = xgemHeader.GetXgemPortId ();
      const Ptr<Ngpon2ConnectionReceiver>& conn = connManager->FindDsConnByXgemPort(portId);

      if(conn!=0)  //whether this XGEM frame is for this ONU
      {
        const Ptr<Packet>& payload = (*it)->GetData();
        NS_ASSERT_MSG((payload->GetSize() > 0), "Data length should not be zero!!!");

        //Ptr<Ngpon2Key> key = linkInfo->GetDsKeyByIndex (xgemHeader.GetKeyIndex());
        //carry out decryption if needed.
 
        Ptr<Packet> sdu = conn->GetPacket4Reassemble();
        if(sdu!=0) { sdu->AddAtEnd(payload); }
        else { sdu = payload; }

        if(xgemHeader.GetLastFragmentFlag()==0) //save back for further reassemble
        {
          conn->SetPacket4Reassemble (sdu);
        }
        else  //send to upper layer
        {          
          if(portId == m_device->GetOnuId( )) { m_device->GetOmciEngine()->ReceiveOmciPacket(sdu); } //send to OMCI
          else //send to upper layers
          {
            const Ptr<Ngpon2OnuTrafficMonitor>& trafficMonitor = m_device->GetTrafficMonitor();
            const Ptr<Ngpon2Channel>& enabledChannel = m_device->GetDwaEngine()->GetEnabledChannel();
            if(trafficMonitor->GetMonitorFlag()) trafficMonitor->MonitorDlRxSdu (enabledChannel->GetChannelId(), portId, sdu->GetSize());
            m_device->SendSduToUpperLayer (sdu);
          }
        } //end for fragmentation state
      } //end for frames whose destination is this ONU
    } //end for non-idle-frames
  } //end for the loop
  return;
}

}//namespace ns3
