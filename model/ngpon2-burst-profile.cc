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

#include "ngpon2-burst-profile.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2BurstProfile");

namespace ns3 {

NS_OBJECT_ENSURE_REGISTERED (Ngpon2BurstProfile);

TypeId 
Ngpon2BurstProfile::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2BurstProfile")
    .SetParent<Object> ()
    .AddConstructor<Ngpon2BurstProfile> ()
  ;
  return tid;
}
TypeId 
Ngpon2BurstProfile::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2BurstProfile::Ngpon2BurstProfile ():
  m_preambleLen(PSBU_PREAMBLE_DEFAULT_LEN),
  m_delimiterLen(PSBU_DELIMITER_DEFAULT_LEN),
  m_fec (true)
{
}
Ngpon2BurstProfile::~Ngpon2BurstProfile ()
{
}




void 
Ngpon2BurstProfile::DeepCopy(const Ptr<Ngpon2BurstProfile>& profile)
{
  m_preambleLen = profile->m_preambleLen;
  m_delimiterLen = profile->m_delimiterLen;
  m_fec = profile->m_fec;
}




}; // namespace ns3
