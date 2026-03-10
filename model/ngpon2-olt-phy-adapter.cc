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

#include "ngpon2-olt-phy-adapter.h"
#include "ngpon2-olt-net-device.h"

#include "ngpon2-psbu.h"
#include "ngpon2-psbd.h"




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltPhyAdapter");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OltPhyAdapter);

TypeId 
Ngpon2OltPhyAdapter::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OltPhyAdapter")
    .SetParent<Ngpon2OltEngine> ()
    .AddConstructor<Ngpon2OltPhyAdapter> ()
  ;
  return tid;
}
TypeId 
Ngpon2OltPhyAdapter::GetInstanceTypeId () const
{
  return GetTypeId ();
}




Ngpon2OltPhyAdapter::Ngpon2OltPhyAdapter () : Ngpon2OltEngine(), m_sfc(0), m_ponid(0)
{
}
Ngpon2OltPhyAdapter::~Ngpon2OltPhyAdapter ()
{
}




void 
Ngpon2OltPhyAdapter::ProcessNgpon2UsBurstFromChannel (const Ptr<Ngpon2UsBurst>& burst, const Ptr<Ngpon2BurstProfile>& profile)
{
  NS_LOG_FUNCTION(this);

  //profile is determined based on the receiving time.
  //it might be used for deserialization, FEC decode, etc. when physical layer details are simulated. 

  return;
}



void
Ngpon2OltPhyAdapter::ProcessFsDsFrameFromUpperLayer (const Ptr<Ngpon2DsFrame>& frame)
{
  NS_LOG_FUNCTION(this);

  Ngpon2Psbd& psbd = frame->GetPsbd();

  psbd.SetPsync(0);                  //currently, we don't care about the value of PSYNC
  psbd.SetSfc(m_sfc++);              //frame counter must be added by one
  psbd.SetPonId (m_ponid);
  psbd.CalculateSfcHec (0);
  psbd.CalculatePonIdHec (m_ponid);

  //FEC and Line Coding are omitted here.

  return;
}




}//namespace ns3
