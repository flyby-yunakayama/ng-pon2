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

#include "ngpon2-onu-engine.h"
#include "ngpon2-onu-net-device.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OnuEngine");

namespace ns3 {

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OnuEngine);

TypeId 
Ngpon2OnuEngine::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OnuEngine")
    .SetParent<Object> ()
  ;
  return tid;
}
TypeId 
Ngpon2OnuEngine::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OnuEngine::Ngpon2OnuEngine ()
{
}
Ngpon2OnuEngine::~Ngpon2OnuEngine ()
{
}




void 
Ngpon2OnuEngine::SetNgpon2OnuNetDevice (const Ptr<Ngpon2OnuNetDevice>& device)
{
  m_device = device;
}
const Ptr<Ngpon2OnuNetDevice>& 
Ngpon2OnuEngine::GetNgpon2OnuNetDevice ( )
{
  NS_ASSERT_MSG((m_device!=0), "Network device has not been set yet.");
  return m_device;
}




}; // namespace ns3

