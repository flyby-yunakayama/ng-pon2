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

#ifndef NGPON2_ONU_FRAMING_ENGINE_H
#define NGPON2_ONU_FRAMING_ENGINE_H

#include "ngpon2-onu-engine.h"

#include "ngpon2-fs-bwmap.h"
#include "ngpon2-fs-ds-frame.h"
#include "ngpon2-fs-us-burst.h"




namespace ns3 {

class Ngpon2OnuFramingEngine : public Ngpon2OnuEngine
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OnuFramingEngine ();
  virtual ~Ngpon2OnuFramingEngine ();

  /**
   * \brief Process the downstream FS frame from OLT. It processes BW-MAP, ploam, and XGEM frames through different engines.
   * \param frame the FS downstream frame to be processed.
   */
  void ParseFsDownstreamFrame (Ngpon2FsDsFrame& frame);

  /**
   * \brief produce the upstream burst according to the BW_MAP.
   * \param usBurst the burst to be composed.
   * \param map the BW_MAP in which this burst is scheduled.
   * \param first the index of the first bandwidth allocation that belongs to this burst
   */
  void ProduceFsUsBurst (Ngpon2FsUsBurst& usBurst, const Ptr<Ngpon2FsBwmap>& map, uint16_t first);

  ///////////////////////////////////////////////////////Required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;

private:

};

}// namespace ns3

#endif // NGPON2_ONU_FRAMING_ENGINE_H
