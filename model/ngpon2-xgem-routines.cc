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

#include "ngpon2-xgem-routines.h"
#include "ngpon2-net-device.h"




namespace ns3 {

Ptr<Ngpon2XgemFrame>
Ngpon2XgemRoutines::CreateIdleXgemFrame (uint32_t frameSize)
{
  NS_ASSERT_MSG(((frameSize%4) == 0 && (frameSize <= NGPON2_XGEM_FRAME_MAXLEN) ),"Idle XGEM frame size is too long or the size is not a multiple of 4!!!");

  Ptr<Ngpon2XgemFrame> frame = Create<Ngpon2XgemFrame> ();
  frame->SetType (Ngpon2XgemFrame::NGPON2_XGEM_FRAME_LONG_IDLE);

  Ngpon2XgemHeader& idleHeader = frame->GetXgemHeader ();
  idleHeader.SetXgemPortId(NGPON2_IDLE_XGEM_PORT_ID);
  idleHeader.SetPli(frameSize-Ngpon2XgemHeader::NGPON2_XGEM_HEADER_LENGTH);
  idleHeader.SetKeyIndex(0);
  idleHeader.SetOptions(0);
  idleHeader.SetLastFragmentFlag(1);
  idleHeader.CalculateHec ();

  return frame;
}

Ptr<Ngpon2XgemFrame>
Ngpon2XgemRoutines::CreateShortIdleXgemFrame ( )
{
  Ptr<Ngpon2XgemFrame> frame = Create<Ngpon2XgemFrame> ();
  frame->SetType (Ngpon2XgemFrame::NGPON2_XGEM_FRAME_SHORT_IDLE);

  return frame;
}




Ptr<Ngpon2XgemFrame> 
Ngpon2XgemRoutines::GenerateXgemFrame (const Ptr<Ngpon2NetDevice>& device, const Ptr<Ngpon2ConnectionSender>& conn, uint32_t maxLen, const Ptr<Ngpon2Key>& key, uint8_t keyIndex, bool doSegmentation)
{
  NS_ASSERT_MSG((maxLen % 4 == 0), "maxLen has a strange value!!!");

  bool segmenting = conn->IsSegmentationRunning ( );  //must be called before the call "conn->GetOnePacketForTransmit" that will affect the mode.

  Ptr<Packet> sdu = conn->GetOnePacketForTransmit();
  if(sdu == 0) return 0;  //all packets had been transmitted.

  //////////for sdu that will be segmented, only one event is traced for the first segment.
  if(segmenting ==false)
  {    
    //trace the virtual per-device queue event: dequeue
    device->TraceVirtualQueueDequeueEvent (sdu);

    //for sniffering that one packet is transmitting from this netdevice.
    device->TraceForSniffers (sdu);
  }

  uint32_t sduSize = sdu->GetSize(); //unit:Byte
  uint32_t frameSize = Ngpon2XgemFrame::GetPaddedPayloadSize(sduSize) + Ngpon2XgemHeader::NGPON2_XGEM_HEADER_LENGTH; //unit:Byte
  NS_ASSERT_MSG((frameSize <= NGPON2_XGEM_FRAME_MAXLEN), "The size of the sdu to be generated is too long!!!");

  if(frameSize <= maxLen)
  {
    return CreateXgemFrameWithData(sdu, conn->GetXgemPort(), key, keyIndex, true);
  }
  else if(doSegmentation)
  {
    uint32_t firstSegmentSize = maxLen - Ngpon2XgemHeader::NGPON2_XGEM_HEADER_LENGTH;
    Ptr<Packet> frag0 = sdu->CreateFragment (0, firstSegmentSize); 
    Ptr<Packet> frag1 = sdu->CreateFragment (firstSegmentSize, (sduSize - firstSegmentSize));
    conn->PutRemainingSegmentIntoQueue(frag1);  //push back to tx-queue.

    return CreateXgemFrameWithData(frag0, conn->GetXgemPort(), key, keyIndex, false);
  } else return 0;
}

Ptr<Ngpon2XgemFrame>
Ngpon2XgemRoutines::CreateXgemFrameWithData(const Ptr<Packet>& sdu, uint16_t portId, const Ptr<Ngpon2Key>& key, uint8_t keyIndex, bool lastFrame)
{
  Ptr<Ngpon2XgemFrame> frame = Create<Ngpon2XgemFrame> ();

  frame->SetType (Ngpon2XgemFrame::NGPON2_XGEM_FRAME_WITH_DATA);
  frame->SetData (sdu);

  //Setting Xgem Header
  Ngpon2XgemHeader& xgemHeader = frame->GetXgemHeader();
  xgemHeader.SetPli(sdu->GetSize());
  xgemHeader.SetKeyIndex(keyIndex);
  xgemHeader.SetXgemPortId(portId);
  xgemHeader.SetOptions(0);
  if(lastFrame)	xgemHeader.SetLastFragmentFlag(1);
  else xgemHeader.SetLastFragmentFlag(0);
  xgemHeader.CalculateHec ();

  //ENCRYPTION is omitted for simulation speed.
  return frame;
}

}//namspace ns3
