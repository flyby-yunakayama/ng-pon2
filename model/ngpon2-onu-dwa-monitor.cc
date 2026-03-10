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
#include "ns3/log.h"
#include "ns3/simulator.h"
#include "ns3/string.h"

#include "ngpon2-onu-dwa-monitor.h"
#include "ngpon2-onu-dwa-engine.h"
#include "ngpon2-onu-net-device.h"
#include "ngpon2-channel.h"

#include <fstream>
#include <iostream>




NS_LOG_COMPONENT_DEFINE ("Ngpon2OnuDwaMonitor");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OnuDwaMonitor);

TypeId 
Ngpon2OnuDwaMonitor::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OnuDwaMonitor")
    .SetParent<Ngpon2OnuEngine> ()
    .AddConstructor<Ngpon2OnuDwaMonitor> ()
    .AddAttribute ("OutputFilename",
                   "Name of the file where the results will be saved.",
                   StringValue (""),
                   MakeStringAccessor (&Ngpon2OnuDwaMonitor::SetOutputFilename),
                   MakeStringChecker ())
  ;
  return tid;
}
TypeId
Ngpon2OnuDwaMonitor::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OnuDwaMonitor::Ngpon2OnuDwaMonitor ()
{
}
Ngpon2OnuDwaMonitor::~Ngpon2OnuDwaMonitor ()
{
}

void 
Ngpon2OnuDwaMonitor::SetOutputFilename (std::string outputFilename)
{
  m_outputFilename = outputFilename;
}

void 
Ngpon2OnuDwaMonitor::InitializeFile ()
{
  char filename[256];
  std::ofstream ofs;
  
  sprintf(filename, "%sDwaOnu%dState.txt", m_outputFilename.c_str(), m_device->GetOnuId());
  ofs.open(filename);
  ofs << Simulator::Now().GetNanoSeconds() << "\tAssociated" << std::endl;
  ofs.close();
}

void 
Ngpon2OnuDwaMonitor::SetScheduledSfc ()
{
  char filename[256];
  sprintf(filename, "%sDwaOnu%dState.txt", m_outputFilename.c_str(), m_device->GetOnuId());
  std::ofstream ofs(filename, std::ios::out | std::ios::app);
  
  const Ptr<Ngpon2OnuDwaEngine>& dwaEngine = m_device->GetDwaEngine ( );
  uint16_t sfc = dwaEngine->GetScheduledSfc ();
  uint32_t dsPon = dwaEngine->GetTargetDsPonId ();
  uint32_t usPon = dwaEngine->GetTargetUsPonId ();
  
  ofs << Simulator::Now().GetNanoSeconds() << " Set scheduled SFC: " << sfc << " to DS:" << dsPon << ", US:" << usPon << std::endl;
}

void 
Ngpon2OnuDwaMonitor::MonitorState (Ngpon2OnuDwaEngine::E_onuState state)
{
  char filename[256];
  sprintf(filename, "%sDwaOnu%dState.txt", m_outputFilename.c_str(), m_device->GetOnuId());
  std::ofstream ofs(filename, std::ios::out | std::ios::app);
  
  const Ptr<Ngpon2OnuDwaEngine>& dwaEngine = m_device->GetDwaEngine ( );
  uint8_t chId = dwaEngine->GetEnabledChannel()->GetChannelId();
  ofs << Simulator::Now().GetNanoSeconds() << "\t" << (unsigned)chId << "\t";
  switch (state) {
    break; case Ngpon2OnuDwaEngine::E_associated : ofs << "Associated";
    break; case Ngpon2OnuDwaEngine::E_pending : ofs << "Pending";
    break; case Ngpon2OnuDwaEngine::E_offSync : ofs << "Offsync";
    break; case Ngpon2OnuDwaEngine::E_profileLearning : ofs << "ProfileLearning";
    break; case Ngpon2OnuDwaEngine::E_usTuning : ofs << "UsTuning";
  }
  ofs << std::endl;
}




}//namespace ns3
