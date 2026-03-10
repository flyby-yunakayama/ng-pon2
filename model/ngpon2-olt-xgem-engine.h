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

#ifndef NGPON2_OLT_XGEM_ENGINE_H
#define NGPON2_OLT_XGEM_ENGINE_H

#include <vector>

#include "ngpon2-olt-engine.h"
#include "ngpon2-xgem-frame.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The class is just used to parse and generate xgem lists at OLT side. 
 *        It also calls downstream scheduler to decide the packets to be transmitted.
 *
 */
class Ngpon2OltXgemEngine : public Ngpon2OltEngine
{
public:

  Ngpon2OltXgemEngine ();
  virtual ~Ngpon2OltXgemEngine ();




  //////////////////////////////////////////////////Main functions

  /**
   * \brief receive a list of XGEM Frames from lower layer (the peer). 
   * \param onuId the ID of the ONU who sends these frames to OLT
   * \param allocId the Alloc-ID that these frames belong to.
   */
  void ProcessXgemFramesFromLowerLayer(std::vector<Ptr<Ngpon2XgemFrame> >& xgemFrames, uint16_t onuId, uint16_t allocId);

  /**
   * \brief generate a list of XGEM Frames to be transmitted in downstream (payload of Ngpon2FsDsFrame).
   * \param xgemFrames the list that the generated unicast xgem frames will be put into
   * \param broadcastXgemFrames the list that the generated broadcast xgem frames will be put into
   * \param bitmap the bitmap used to specifies the served ONUs
   * \param payloadLength the total length of these generated frames (unit: byte)
   */
  void GenerateFramesToTransmit(std::vector<Ptr<Ngpon2XgemFrame> >& xgemFrames, std::vector<Ptr<Ngpon2XgemFrame> >& broadcastXgemFrames, 
                                std::vector<uint8_t>& bitmap, uint32_t payloadLength);

  void SetChannelId (uint8_t channelId);

  uint8_t GetChannelId () const;




  /*Functions required by NS-3*/
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;

private:
  uint8_t m_channelId; // Channel ID

  /* more variables may be needed */

};

inline void 
Ngpon2OltXgemEngine::SetChannelId (uint8_t channelId)
{
  m_channelId = channelId;
}

inline uint8_t 
Ngpon2OltXgemEngine::GetChannelId () const
{
  return m_channelId;
}

}//namespace ns3

#endif // NGPON2_OLT_XGEM_ENGINE_H
