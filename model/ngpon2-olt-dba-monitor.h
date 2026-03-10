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

#ifndef NGPON2_OLT_DBA_MONITOR_H
#define NGPON2_OLT_DBA_MONITOR_H

#include "ns3/object.h"

#include "ngpon2-ds-frame.h"
#include "ngpon2-olt-engine.h"
#include "ngpon2-tcont-olt.h"
#include "ngpon2-channel.h"




namespace ns3{

/**
 * \ingroup ngpon2
 * \brief The class used to monitor DBA functions of NG-PON2 at OLT side. 
 *
 */

class Ngpon2OltDbaMonitor : public Ngpon2OltEngine
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OltDbaMonitor ();
  virtual ~Ngpon2OltDbaMonitor ();

  void SetOutputFilename (std::string outputFilename);
  void InitializeFile (uint8_t numChannel);

  void MonitorBwMap (const Ptr<Ngpon2DsFrame>& dsFrame);
  void MonitorStatusReport (uint8_t channelId, const Ptr<Ngpon2FsDbru>& report, uint16_t onuId, uint16_t allocId);
  void MonitorDbruForBwMapGeneration (uint16_t allocId, uint16_t onuId, const Ptr<Ngpon2FsDbru>& dbru);
  void MonitorAllocation (uint8_t channelId, uint16_t allocId, uint32_t size2Assign, uint16_t allocatedSize);

  //////////////////////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;

protected:




private:




protected:




private:
  std::string m_outputFilename;

};

///////////////////////////////////////////////////INLINE FUNCTIONS




}; // namespace ns3
#endif /* NGPON2_OLT_DBA_MONITOR_H */
