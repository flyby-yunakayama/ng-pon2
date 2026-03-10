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

#ifndef NGPON2_ONU_XGEM_ENGINE_H
#define NGPON2_ONU_XGEM_ENGINE_H

#include <vector>

#include "ngpon2-onu-engine.h"
#include "ngpon2-xgem-frame.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The class is just used to parse and generate xgem lists at ONU side. 
 *        When producing the payload of upstream burst, it follows the bwmap from OLT.
 *
 */
class Ngpon2OnuXgemEngine : public Ngpon2OnuEngine
{
public:

  Ngpon2OnuXgemEngine ();
  virtual ~Ngpon2OnuXgemEngine ();

  //////////////////////////////////////////////////////////Main functions
  /**
   * \brief receive a list of XGEM Frames from lower layer (the peer). 
   */
  void ProcessXgemFramesFromLowerLayer(std::vector<Ptr<Ngpon2XgemFrame> >& xgemFrames);

  /**
   * \brief generate a list of XGEM Frames to be transmitted in upstream direction (payload of Ngpon2FsUsAllocation).
   * \param xgemFrames the list that the generated xgem frames will be put into
   * \param payloadLength the total length of these generated frames (unit: byte)
   * \param allocId the T-CONT that these frames belong to. 
   */
  void GenerateFramesToTransmit(std::vector<Ptr<Ngpon2XgemFrame> >& xgemFrames, uint32_t payloadLength, uint16_t allocId);

  //////////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;

private:

  /* more variables may be needed */

};

}// namespace ns3

#endif // NGPON2_ONU_XGEM_ENGINE_H
