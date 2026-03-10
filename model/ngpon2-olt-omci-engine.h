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

#ifndef NGPON2_OLT_OMCI_ENGINE_H
#define NGPON2_OLT_OMCI_ENGINE_H

#include "ns3/packet.h"

#include "ngpon2-olt-engine.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief OMCI Engine at OLT-side. Currently, we just implement the interfaces.
 *
 */
class Ngpon2OltOmciEngine : public Ngpon2OltEngine
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OltOmciEngine ();
  virtual ~Ngpon2OltOmciEngine ();




  ////////////////////////////////////////////////////operations
  /**
   * \brief receive and process one OMCI packet.
   * \param omciPacket OMCI packet from ONU
   */
  void ReceiveOmciPacket (const Ptr<Packet>& omciPacket);

  /**
   * \brief generate one OMCI packet and put it into the corresponding queue.
   * \param type the type of the OMCI packet to be generated.
   * \param into the content to be put into the OMCI packet.
   */
  void GenerateOmciPacket4Transmit (uint16_t type, void * info);

  void SetChannelId (uint8_t channelId);

  uint8_t GetChannelId () const;




  /////////////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;

private:
  uint8_t m_channelId; // Channel ID

  /* more variables may be needed */

};




inline void 
Ngpon2OltOmciEngine::SetChannelId (uint8_t channelId)
{
  m_channelId = channelId;
}

inline uint8_t 
Ngpon2OltOmciEngine::GetChannelId () const
{
  return m_channelId;
}




}; // namespace ns3

#endif // NGPON2_OLT_OMCI_ENGINE_H
