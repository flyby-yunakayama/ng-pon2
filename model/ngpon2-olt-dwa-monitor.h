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

#ifndef NGPON2_OLT_DWA_MONITOR_H
#define NGPON2_OLT_DWA_MONITOR_H

#include "ns3/object.h"

#include "ngpon2-ds-frame.h"
#include "ngpon2-olt-engine.h"
#include "ngpon2-tcont-olt.h"
#include "ngpon2-channel.h"


namespace ns3{

/**
 * \ingroup ngpon2
 * \brief The class used to monitor DWA functions of NG-PON2 at OLT side. 
 *
 */

class Ngpon2OltDwaMonitor : public Ngpon2OltEngine
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OltDwaMonitor ();
  virtual ~Ngpon2OltDwaMonitor ();

  void SetOutputFilename (std::string outputFilename);
  void InitializeFile (uint8_t numChannel);

  void AddOnu (uint16_t onuId);

  void MonitorOnuState (uint8_t numChannel, uint16_t onuId, std::vector< Ngpon2OltDwaEngine::E_oltState > state);
  
  void MonitorOnuPerChannel (uint8_t numChannel);




  //////////////////////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;

protected:




private:




protected:




private:
  std::string m_outputFilename;
  std::vector<uint16_t> m_onuId;

};

///////////////////////////////////////////////////INLINE FUNCTIONS




}; // namespace ns3
#endif /* NGPON2_OLT_DWA_MONITOR_H */
