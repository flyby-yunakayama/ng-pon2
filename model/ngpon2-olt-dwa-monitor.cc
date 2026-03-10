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

#include "ngpon2-olt-dwa-engine.h"
#include "ngpon2-olt-dwa-monitor.h"
#include "ngpon2-olt-net-device.h"
#include "ngpon2-channel.h"

#include <fstream>
#include <iostream>




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltDwaMonitor");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OltDwaMonitor);

TypeId 
Ngpon2OltDwaMonitor::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OltDwaMonitor")
    .SetParent<Ngpon2OltEngine> ()
    .AddConstructor<Ngpon2OltDwaMonitor> ()
    .AddAttribute ("OutputFilename",
                   "Name of the file where the results will be saved.",
                   StringValue (""),
                   MakeStringAccessor (&Ngpon2OltDwaMonitor::SetOutputFilename),
                   MakeStringChecker ())
  ;
  return tid;
}
TypeId
Ngpon2OltDwaMonitor::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OltDwaMonitor::Ngpon2OltDwaMonitor ()
{
  m_onuId.clear();
}
Ngpon2OltDwaMonitor::~Ngpon2OltDwaMonitor ()
{
}

void 
Ngpon2OltDwaMonitor::SetOutputFilename (std::string outputFilename)
{
  m_outputFilename = outputFilename;
}

void 
Ngpon2OltDwaMonitor::AddOnu (uint16_t onuId)
{
  m_onuId.push_back(onuId);
}

void 
Ngpon2OltDwaMonitor::InitializeFile (uint8_t numChannel)
{
  char filename[256];
  std::ofstream ofs;
  
  sprintf(filename, "%sDwaOltOnuState.txt", m_outputFilename.c_str());
  ofs.open(filename);
  ofs << "time[ns]\tonu";
  for(uint8_t ch = 0; ch < numChannel; ch++) {
    ofs << "\tch" << unsigned(ch);
  }
  ofs << std::endl;
  ofs.close();
  
  sprintf(filename, "%sDwaOltOnuPerChannel.txt", m_outputFilename.c_str());
  ofs.open(filename);
  ofs << "time[ns]";
  for(uint8_t ch = 0; ch < numChannel; ch++) {
    ofs << "\tch" << unsigned(ch);
  }
  ofs << std::endl;
  ofs.close();
}

void 
Ngpon2OltDwaMonitor::MonitorOnuState (uint8_t numChannel, uint16_t onuId, std::vector< Ngpon2OltDwaEngine::E_oltState > state)
{
  char filename[256];
  sprintf(filename, "%sDwaOltOnuState.txt", m_outputFilename.c_str());
  std::ofstream ofs(filename, std::ios::out | std::ios::app);
  
  ofs << Simulator::Now().GetNanoSeconds() << "\t" << onuId;
  for(uint8_t ch = 0; ch < numChannel; ch++) {
    switch (state[ch]) {
      break; case Ngpon2OltDwaEngine::E_unaware : ofs << "\tUnaware";
      break; case Ngpon2OltDwaEngine::E_expecting : ofs << "\tExpecting";
      break; case Ngpon2OltDwaEngine::E_hosting : ofs << "\tHosting";
      break; case Ngpon2OltDwaEngine::E_redirecting : ofs << "\tRedirecting";
      break; case Ngpon2OltDwaEngine::E_seeingOff : ofs << "\tSeeing-Off";
    }
    //ofs << "\t" << state[ch];
  }
  ofs << std::endl;
  ofs.close();
}

void 
Ngpon2OltDwaMonitor::MonitorOnuPerChannel (uint8_t numChannel)
{
  const Ptr<Ngpon2OltDwaEngine>& dwaEngine = m_device->GetDwaEngine ( );
  std::vector<uint16_t> numOnu;
  numOnu.clear();
  for(uint8_t i = 0; i < numChannel; i++) numOnu.push_back(0);
  
  for(uint16_t i = 0; i < m_onuId.size(); i++) {
    uint16_t onuId = m_onuId[i];
    const Ptr<Ngpon2Channel>& ch = dwaEngine->GetEnabledChannel(onuId);
    uint8_t chId = ch->GetChannelId ();
    Ngpon2OltDwaEngine::E_oltState state = dwaEngine->GetOnuState(onuId, chId);
    if(state == Ngpon2OltDwaEngine::E_hosting) {
      numOnu[chId] += 1;
    }
  }
  
  char filename[256];
  sprintf(filename, "%sDwaOltOnuPerChannel.txt", m_outputFilename.c_str());
  std::ofstream ofs(filename, std::ios::out | std::ios::app);
  ofs << Simulator::Now().GetNanoSeconds();
  for(uint8_t ch = 0; ch < numChannel; ch++) {
    ofs << "\t" << numOnu[ch];
  }
  ofs << std::endl;
  ofs.close();
  
}




}//namespace ns3
