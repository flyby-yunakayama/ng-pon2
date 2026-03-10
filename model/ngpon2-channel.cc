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
#include "ns3/uinteger.h"

#include "ngpon2-channel.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2Channel");

namespace ns3 {

NS_OBJECT_ENSURE_REGISTERED (Ngpon2Channel);

TypeId 
Ngpon2Channel::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2Channel")
    .SetParent<PonChannel> ()
    .AddConstructor<Ngpon2Channel> ()
    .AddAttribute ("LogicOneWayPropDelay", 
                   "The logical one way delay agreed by the whole network (OLT and all ONUs). Its unit is nanosecond and should be the sum of maximal propagation delay, processing delay, etc.",
                   UintegerValue (Ngpon2Channel::DEFAULT_LOGIC_ONE_WAY_DELAY),
                   MakeUintegerAccessor (&Ngpon2Channel::m_logicOneWayDelay),
                   MakeUintegerChecker<uint32_t> ())
  ;
  return tid;
}
TypeId 
Ngpon2Channel::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2Channel::Ngpon2Channel () : PonChannel(), m_onuDevices(0), m_onuPropDelays(0)
{
}
Ngpon2Channel::~Ngpon2Channel ()
{
}




} // namespace ns3
