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

#include "ngpon2-olt-omci-engine.h"
#include "ngpon2-olt-net-device.h"

#include "ngpon2-olt-conn-manager.h"
#include "ngpon2-connection-sender.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltOmciEngine");

namespace ns3 {

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OltOmciEngine);

TypeId 
Ngpon2OltOmciEngine::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OltOmciEngine")
    .SetParent<Ngpon2OltEngine> ()
    .AddConstructor<Ngpon2OltOmciEngine> ()
  ;
  return tid;
}
TypeId 
Ngpon2OltOmciEngine::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}




Ngpon2OltOmciEngine::Ngpon2OltOmciEngine (): Ngpon2OltEngine ()
{
}
Ngpon2OltOmciEngine::~Ngpon2OltOmciEngine ()
{
}




void 
Ngpon2OltOmciEngine::ReceiveOmciPacket (const Ptr<Packet>& omciPacket)
{
  NS_LOG_FUNCTION(this);

  return;
}

void
Ngpon2OltOmciEngine::GenerateOmciPacket4Transmit (uint16_t type, void * info)
{
  NS_LOG_FUNCTION(this);

  //below is just one example.
  Ptr<Packet> pkt = Create<Packet>();

  Ptr<Ngpon2OltConnManager> connManager = m_device->GetConnManager ( );

  uint16_t onuId = 11;

  Ptr<Ngpon2ConnectionSender> conn = connManager->FindDsOmciConnByOnuId(onuId);
  if(conn!=0) conn->ReceiveUpperLayerSdu(pkt);
  return;
}




}; // namespace ns3

