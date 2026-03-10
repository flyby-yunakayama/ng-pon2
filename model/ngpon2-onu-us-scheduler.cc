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

#include "ngpon2-onu-us-scheduler.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OnuUsScheduler");

namespace ns3 {

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OnuUsScheduler);

TypeId 
Ngpon2OnuUsScheduler::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OnuUsScheduler")
    .SetParent<Object> ()
  ;
  return tid;
}
TypeId 
Ngpon2OnuUsScheduler::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OnuUsScheduler::Ngpon2OnuUsScheduler ():m_tcontOnu(0), m_nullConn(0)
{
}
Ngpon2OnuUsScheduler::~Ngpon2OnuUsScheduler ()
{
}




const Ptr<Ngpon2TcontOnu>& 
Ngpon2OnuUsScheduler::GetTcontOnu ( ) const
{
  NS_ASSERT_MSG((m_tcontOnu!=0), "TCONT-ONU has not been set yet.");
  return m_tcontOnu;
}
void 
Ngpon2OnuUsScheduler::SetTcontOnu (const Ptr<Ngpon2TcontOnu>& tcont)
{
  m_tcontOnu = tcont;
}

}; // namespace ns3
