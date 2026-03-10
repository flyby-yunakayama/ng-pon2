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
#ifndef NGPON2_OLT_FRAMING_ENGINE_H
#define NGPON2_OLT_FRAMING_ENGINE_H

#include "ns3/packet.h"

#include "ngpon2-olt-engine.h"
#include "ngpon2-fs-ds-frame.h"
#include "ngpon2-fs-us-burst.h"




namespace ns3 {

class Ngpon2OltFramingEngine : public Ngpon2OltEngine
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OltFramingEngine ();
  virtual ~Ngpon2OltFramingEngine ();

  /**
   * \brief produce the Ngpon2FsDsFrame to be passed to the PHY adaptation layer
   * \param frame the Ngpon2FsDsFrame to be filled
   */
  void ProduceFsDsFrame (Ngpon2FsDsFrame& fsDsFrame);

  /**
   * \brief Parse the upstream FS burst. 
   * Since the burst may contain multiple lists of packets from different T-CONTs, 
   * framing engine will call xgem engine directly (for multiple times) to process these payloads.
   * \param burst the upstream FS burst
   */
  void ParseFsUpstreamBurst (Ngpon2FsUsBurst& burst);

  void SetChannelId (uint8_t channelId);

  uint8_t GetChannelId () const;




  /////////////////////////////////////////////////////Required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;

private:
  uint8_t m_channelId; // Channel ID. // nkym

};

inline void 
Ngpon2OltFramingEngine::SetChannelId (uint8_t channelId)
{
  m_channelId = channelId;
}

inline uint8_t 
Ngpon2OltFramingEngine::GetChannelId () const
{
  return m_channelId;
}




}// namespace ns3

#endif // NGPON2_OLT_FRAMING_ENGINE_H
