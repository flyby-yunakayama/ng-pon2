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
#include "ns3/uinteger.h"

#include "ngpon2-olt-net-device.h"
#include "ngpon2-olt-cooperation-interface-read.h"

#include <fstream>
#include <iostream>




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltCooperationInterfaceRead");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OltCooperationInterfaceRead);

TypeId 
Ngpon2OltCooperationInterfaceRead::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OltCooperationInterfaceRead")
    .SetParent<Ngpon2OltEngine> ()
    .AddConstructor<Ngpon2OltCooperationInterfaceRead> ()
    .AddAttribute ("InputFilename",
                   "Name of the file where the scheduling results will be saved.",
                   StringValue (""),
                   MakeStringAccessor (&Ngpon2OltCooperationInterfaceRead::SetInputFilename),
                   MakeStringChecker ())
    .AddAttribute ("MonitorInterval",
                   "The interval of monitoring.",
                   UintegerValue (1000000), // nanosecond
                   MakeUintegerAccessor (&Ngpon2OltCooperationInterfaceRead::m_monitorInterval),
                   MakeUintegerChecker<uint32_t> ())
    .AddAttribute ("CalculationCycle",
                   "The number of request calculation cycle.",
                   UintegerValue (10),
                   MakeUintegerAccessor (&Ngpon2OltCooperationInterfaceRead::m_calculationCycle),
                   MakeUintegerChecker<uint8_t> ())
    .AddAttribute ("NumberOfCell",
                   "The number of cell(RRH).",
                   UintegerValue (4),
                   MakeUintegerAccessor (&Ngpon2OltCooperationInterfaceRead::m_numCell),
                   MakeUintegerChecker<uint8_t> ())
  ;
  return tid;
}
TypeId
Ngpon2OltCooperationInterfaceRead::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OltCooperationInterfaceRead::Ngpon2OltCooperationInterfaceRead ()
{
}
Ngpon2OltCooperationInterfaceRead::~Ngpon2OltCooperationInterfaceRead ()
{
}

void 
Ngpon2OltCooperationInterfaceRead::SetInputFilename (std::string inputFilename)
{
  m_inputFilename = inputFilename;
}

void 
Ngpon2OltCooperationInterfaceRead::StartMonitor ()
{
  m_tbs.clear();
  for(uint8_t cycle = 0; cycle < m_calculationCycle; cycle++)
  {
    std::vector<uint16_t> array;
    array.clear();
    for(uint8_t cell = 0; cell < m_numCell; cell++)
    {
      array.push_back(0);
    }
    m_tbs.push_back(array);
  }
  Simulator::Schedule (NanoSeconds(m_monitorInterval), &Ngpon2OltCooperationInterfaceRead::GetStatsPeriodically, this);
}

void 
Ngpon2OltCooperationInterfaceRead::GetStatsPeriodically( )
{
  int64_t time = Simulator::Now ().GetMilliSeconds ();
  std::stringstream ss;
  ss << time;
  std::string timeString = ss.str();
  std::string filename = m_inputFilename + "lteNgpon2CoopSch" + timeString + ".txt";
  
  uint8_t cycle = time % m_calculationCycle;
  for(uint8_t cell = 0; cell < m_numCell; cell++)
  {
    m_tbs[cycle][cell] = 0;
  }
  
  std::ifstream ifs(filename.c_str(), std::ios::in);
  std::string ln;
  while(getline(ifs, ln)) {
    std::istringstream stream(ln);
    std::string str;
    double val;
    std::vector<double> vec;
    vec.clear();
    while(getline(stream, str, ' ')) {
      std::stringstream ss(str);
      ss >> val;
      vec.push_back(val);
    }
    uint16_t cellId = (uint16_t)vec.at(0); // cellId
    //uint16_t ueId = (uint16_t)vec.at(1); // m_rnti
    uint16_t tbs = (uint16_t)vec.at(2); // m_tbs
    m_tbs[cycle][cellId] += tbs;
  }
  
  Simulator::Schedule (NanoSeconds(m_monitorInterval), &Ngpon2OltCooperationInterfaceRead::GetStatsPeriodically, this);
}




}//namespace ns3
