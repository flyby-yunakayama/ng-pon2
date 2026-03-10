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

#include "ns3/ngpon2-connection-receiver.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2ConnectionReceiver");

namespace ns3 {

NS_OBJECT_ENSURE_REGISTERED (Ngpon2ConnectionReceiver);

TypeId
Ngpon2ConnectionReceiver::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2ConnectionReceiver")
    .SetParent<Ngpon2Connection> ()
    .AddConstructor<Ngpon2ConnectionReceiver> ()
  ;
  return tid;
}
TypeId
Ngpon2ConnectionReceiver::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}




Ngpon2ConnectionReceiver::Ngpon2ConnectionReceiver () : Ngpon2Connection(),
  m_pkt4Reassemble(0)
{
}
Ngpon2ConnectionReceiver::~Ngpon2ConnectionReceiver ()
{
}




}; // namespace ns3
