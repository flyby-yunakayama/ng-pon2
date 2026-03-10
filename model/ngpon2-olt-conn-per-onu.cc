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

#include "ngpon2-olt-conn-per-onu.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltConnPerOnu");

namespace ns3 {

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OltConnPerOnu);

TypeId 
Ngpon2OltConnPerOnu::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OltConnPerOnu")
    .SetParent<Object> ()
    .AddConstructor<Ngpon2OltConnPerOnu> ()
  ;
  return tid;
}
TypeId 
Ngpon2OltConnPerOnu::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OltConnPerOnu::Ngpon2OltConnPerOnu ():
  m_onuId(0),
  m_tconts(0),
  m_connections(0)
{
}
Ngpon2OltConnPerOnu::~Ngpon2OltConnPerOnu ()
{
}




}; // namespace ns3
