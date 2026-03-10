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

#include "ngpon2-key.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2Key");

namespace ns3 {
NS_OBJECT_ENSURE_REGISTERED (Ngpon2Key);

TypeId 
Ngpon2Key::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2Key")
    .SetParent<Object> ()
    .AddConstructor<Ngpon2Key> ()
  ;
  return tid;
}
TypeId 
Ngpon2Key::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2Key::Ngpon2Key ()
{
}
Ngpon2Key::~Ngpon2Key ()
{
}

void 
Ngpon2Key::DeepCopy(const Ptr<Ngpon2Key>& key)
{
}

}; // namespace ns3

