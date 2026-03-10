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

#include "ngpon2-onu-phy-adapter.h"
#include "ngpon2-onu-net-device.h"
/*
#include "ngpon2-psbu.h"
#include "ngpon2-psbd.h"
*/




NS_LOG_COMPONENT_DEFINE ("Ngpon2OnuPhyAdapter");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OnuPhyAdapter);

TypeId 
Ngpon2OnuPhyAdapter::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OnuPhyAdapter")
    .SetParent<Ngpon2OnuEngine> ()
    .AddConstructor<Ngpon2OnuPhyAdapter> ()
  ;
  return tid;
}
TypeId 
Ngpon2OnuPhyAdapter::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OnuPhyAdapter::Ngpon2OnuPhyAdapter () : Ngpon2OnuEngine(), m_sfc(0), m_ponid(0)
{
}
Ngpon2OnuPhyAdapter::~Ngpon2OnuPhyAdapter ()
{
}




void
Ngpon2OnuPhyAdapter::ProcessNgpon2DsFrameFromChannel (const Ptr<Ngpon2DsFrame>& frame)
{
  NS_LOG_FUNCTION(this);

  NS_ASSERT_MSG((frame!=0), "The downstream to be processed is zero!!!");
  //FEC and Line decode are omitted here.
  //We also assume that data is received successfully (w/o error). May change in the future to simulate corruption

  Ngpon2Psbd& psbd = frame->GetPsbd ();
  m_sfc = psbd.GetSfc();

  const Ptr<Ngpon2OnuDwaEngine>& dwaEngine = m_device->GetDwaEngine ();
  if(dwaEngine->GetState () == Ngpon2OnuDwaEngine::E_pending) // operation state == Pending
  {
    uint16_t sfc16 = m_sfc & 0xffff; // the 16 least significant bits of local SFC copied from PSBd of DS PHY frame
    if(sfc16 == dwaEngine->GetScheduledSfc ()) // if recorded scheduledSfc matches
    {
      uint32_t ponId = GetPonid () & 0xffffffff;
      dwaEngine->StartTuning (ponId);
    }
  }

  return;
}

void 
Ngpon2OnuPhyAdapter::ProcessFsBurstFromUpperLayer (const Ptr<Ngpon2UsBurst>& burst, const Ptr<Ngpon2BurstProfile>& profile)
{
  //TODO: Currently, we don't care the content of preamble and delimiter.
  //      In the future, we may fill the values suggested by the standard.
  //      Several byte arrays may be added to Ngpon2OnuPhyAdapter to hold these values.


  //NS_LOG_FUNCTION(this);
  //Ngpon2Psbu& psbu = burst->GetPsbu();
  //uint8_t  tmpData[100];
  //psbu.SetPreamble(tmpData, profile->GetPreambleLen ());
  //psbu.SetDelimiter(tmpData, profile->GetDelimiterLen ());



  //the potential FEC and Line Coding are omitted here.

  return;
}




}//namespace ns3
