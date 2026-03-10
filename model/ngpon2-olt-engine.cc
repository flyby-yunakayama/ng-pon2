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

#include "ngpon2-olt-engine.h"
#include "ngpon2-olt-net-device.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltEngine");

namespace ns3 {

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OltEngine);

TypeId 
Ngpon2OltEngine::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OltEngine")
    .SetParent<Object> ()
  ;
  return tid;
}
TypeId 
Ngpon2OltEngine::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OltEngine::Ngpon2OltEngine ()
{
}
Ngpon2OltEngine::~Ngpon2OltEngine ()
{
}




void 
Ngpon2OltEngine::SetNgpon2OltNetDevice (const Ptr<Ngpon2OltNetDevice>& device)
{
  m_device = device;
}
const Ptr<Ngpon2OltNetDevice>& 
Ngpon2OltEngine::GetNgpon2OltNetDevice ( )
{
  NS_ASSERT_MSG((m_device!=0), "Network device has not been set yet.");
  return m_device;
}




}; // namespace ns3

