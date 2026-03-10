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

#ifndef NGPON2_ONU_PHY_ADAPTER_H
#define NGPON2_ONU_PHY_ADAPTER_H

#include "ngpon2-onu-engine.h"

#include "ngpon2-ds-frame.h"
#include "ngpon2-us-burst.h"
#include "ngpon2-burst-profile.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief PHY and PHY-adaptation layers at ONU-side.
 */
class Ngpon2OnuPhyAdapter : public Ngpon2OnuEngine
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OnuPhyAdapter ();
  virtual ~Ngpon2OnuPhyAdapter ();

  /////////////////////Main functions
  void ProcessNgpon2DsFrameFromChannel (const Ptr<Ngpon2DsFrame>& frame); 
  void ProcessFsBurstFromUpperLayer (const Ptr<Ngpon2UsBurst>& burst, const Ptr<Ngpon2BurstProfile>& profile);

  void SetPonid (uint64_t id);
  uint64_t GetPonid ( ) const;

  void SetSfc (uint64_t sfc);
  uint64_t GetSfc ( ) const;

  void SetChannelId (uint8_t channelId);
  uint8_t GetChannelId () const;




  //////////////////////////////////////////Required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;

private:
  uint8_t m_channelId; // Channel ID

  //PON ID and Frame Counter used in downstream frame header
  uint64_t  m_sfc;                //51bits
  uint64_t  m_ponid;              //51bits

/** Suggested values for preamble and delimiter; may be used in the future.

Preamble            32-bit delimiter                    64-bit delimiter
0x BB52 1E26        0x A376 70C9                        0x B9D4 3E68 462B C197 
                    0x 4BDE 1B90 (FEC on)               0x B9D4 3E68 462B C197 (FEC on)
                    0x A376 70C9 (FEC off)              0x B752 1F06 48AD E879 (FEC off)
0x AAAA AAAA        0x AD4C C30F                        0x B3BD D310 B2C5 0FA1
                    0x A566 79E0 (FEC on)               0x B3BD D310 B2C5 0FA1 (FEC on)
                    0x AD4C C30F (FEC off)              0x CE99 CE5E 5028 B41F (FEC off) 
**********/

};




inline void 
Ngpon2OnuPhyAdapter::SetPonid (uint64_t id)
{
  m_ponid = id;
}
inline uint64_t 
Ngpon2OnuPhyAdapter::GetPonid ( ) const
{
  return m_ponid;
}

inline void 
Ngpon2OnuPhyAdapter::SetSfc (uint64_t sfc)
{
  m_sfc = sfc;
}
inline uint64_t 
Ngpon2OnuPhyAdapter::GetSfc ( ) const
{
  return m_sfc;
}

inline void 
Ngpon2OnuPhyAdapter::SetChannelId (uint8_t channelId)
{
  m_channelId = channelId;
}

inline uint8_t 
Ngpon2OnuPhyAdapter::GetChannelId () const
{
  return m_channelId;
}




}// namespace ns3

#endif // NGPON2_ONU_PHY_ADAPTER_H
