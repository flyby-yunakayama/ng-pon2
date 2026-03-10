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

#ifndef NGPON2_ONU_DBA_MONITOR_H
#define NGPON2_ONU_DBA_MONITOR_H

#include "ns3/object.h"

#include "ngpon2-ds-frame.h"
#include "ngpon2-onu-engine.h"
#include "ngpon2-tcont-olt.h"
#include "ngpon2-channel.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The class used to instantiate DBA functions of NG-PON2 at ONU side. 
 *        It is responsible to report queue status and upload data according to BWmap.
 *        When multiple upstream connections belong to the same Alloc-ID, there is a per-AllocID upstream scheduler used to schedule these connections based on BWmap and their QoS parameters.
 *
 */
class Ngpon2OnuDbaMonitor : public Ngpon2OnuEngine
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OnuDbaMonitor ();
  virtual ~Ngpon2OnuDbaMonitor ();

  void SetOutputFilename (std::string outputFilename);
  void InitializeFile ();

  void MonitorBwAllocation (const Ptr<Ngpon2FsBwAllocation>& bwAlloc);
  
  //void MonitorStatusReport (uint8_t channelId, const Ptr<Ngpon2FsDbru>& report, uint16_t onuId, uint16_t allocId);




  //////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;

private:
  std::string m_outputFilename;




};

}; // namespace ns3

#endif // NGPON2_ONU_DBA_MONITOR_H
