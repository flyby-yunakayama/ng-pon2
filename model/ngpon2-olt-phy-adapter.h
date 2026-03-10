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
#ifndef NGPON2_OLT_PHY_ADAPTER_H
#define NGPON2_OLT_PHY_ADAPTER_H

#include "ngpon2-olt-engine.h"

#include "ngpon2-burst-profile.h"
#include "ngpon2-ds-frame.h"
#include "ngpon2-us-burst.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief PHY and PHY-adaptation layers at OLT-side.
 *
 */

class Ngpon2OltPhyAdapter : public Ngpon2OltEngine
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OltPhyAdapter ();
  virtual ~Ngpon2OltPhyAdapter ();


  /////////////////////Inherited from Ngpon2Phy
  void ProcessNgpon2UsBurstFromChannel (const Ptr<Ngpon2UsBurst>& burst, const Ptr<Ngpon2BurstProfile>& profile);
  void ProcessFsDsFrameFromUpperLayer (const Ptr<Ngpon2DsFrame>& frame);


  ////////////////////////Member variables accessors
  void SetPonid (uint64_t id);
  uint64_t GetPonid ( ) const;

  void SetSfc (uint64_t sfc);
  uint64_t GetSfc ( ) const;

  void SetChannelId (uint8_t channelId);

  uint8_t GetChannelId () const;




  //////////////////////////////////////Required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;




private:
  uint8_t m_channelId; // Channel ID

  //PON ID and Frame Counter used in downstream frame header
  uint64_t  m_sfc;                //51bits
  uint64_t  m_ponid;              //51bits

};




inline void 
Ngpon2OltPhyAdapter::SetPonid (uint64_t id)
{
  m_ponid = id;
}
inline uint64_t 
Ngpon2OltPhyAdapter::GetPonid ( ) const
{
  return m_ponid;
}

inline void 
Ngpon2OltPhyAdapter::SetSfc (uint64_t sfc)
{
  m_sfc = sfc;
}
inline uint64_t 
Ngpon2OltPhyAdapter::GetSfc ( ) const
{
  return m_sfc;
}

inline void 
Ngpon2OltPhyAdapter::SetChannelId (uint8_t channelId)
{
  m_channelId = channelId;
}

inline uint8_t 
Ngpon2OltPhyAdapter::GetChannelId () const
{
  return m_channelId;
}

}// namespace ns3

#endif // NGPON2_OLT_PHY_ADAPTER_H
