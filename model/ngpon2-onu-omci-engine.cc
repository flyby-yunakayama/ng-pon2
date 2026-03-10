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

#include "ngpon2-onu-omci-engine.h"
#include "ngpon2-onu-net-device.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OnuOmciEngine");

namespace ns3 {

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OnuOmciEngine);

TypeId 
Ngpon2OnuOmciEngine::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OnuOmciEngine")
    .SetParent<Ngpon2OnuEngine> ()
    .AddConstructor<Ngpon2OnuOmciEngine> ()
  ;
  return tid;
}
TypeId 
Ngpon2OnuOmciEngine::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OnuOmciEngine::Ngpon2OnuOmciEngine ()
{
}
Ngpon2OnuOmciEngine::~Ngpon2OnuOmciEngine ()
{
}




void 
Ngpon2OnuOmciEngine::ReceiveOmciPacket (const Ptr<Packet>& omciPacket)
{
  NS_LOG_FUNCTION (this);
  return;
}

void
Ngpon2OnuOmciEngine::GenerateOmciPacket4Transmit (uint16_t type, void * info)
{
  NS_LOG_FUNCTION (this);

  //below is just one example.
  Ptr<Packet> pkt = Create<Packet>();

  Ptr<Ngpon2OnuNetDevice> onuDevice = DynamicCast<Ngpon2OnuNetDevice, Ngpon2NetDevice> (m_device);
  Ptr<Ngpon2OnuConnManager> connManager = onuDevice->GetConnManager ( );

  Ptr<Ngpon2ConnectionSender> conn=connManager->FindUsOmciConn();
  if(conn!=0) conn->ReceiveUpperLayerSdu(pkt);
  return;
}




}; // namespace ns3

