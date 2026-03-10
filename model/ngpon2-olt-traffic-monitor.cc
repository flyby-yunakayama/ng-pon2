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

#include "ngpon2-olt-traffic-monitor.h"
#include "ngpon2-olt-net-device.h"
#include "ngpon2-channel.h"

#include <fstream>
#include <iostream>
#include <algorithm>




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltTrafficMonitor");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OltTrafficMonitor);

TypeId 
Ngpon2OltTrafficMonitor::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OltTrafficMonitor")
    .SetParent<Ngpon2OltEngine> ()
    .AddConstructor<Ngpon2OltTrafficMonitor> ()
    .AddAttribute ("OutputFilename",
                   "Name of the file where the results will be saved.",
                   StringValue (""),
                   MakeStringAccessor (&Ngpon2OltTrafficMonitor::SetOutputFilename),
                   MakeStringChecker ())
    .AddAttribute ("MonitorInterval",
                   "The interval of traffic monitoring.",
                   UintegerValue (125000), // nanosecond
                   MakeUintegerAccessor (&Ngpon2OltTrafficMonitor::m_monitorInterval),
                   MakeUintegerChecker<uint32_t> ())
    .AddAttribute ("MonitorOffset",
                   "The interval of traffic monitoring.",
                   UintegerValue (125000), // nanosecond
                   MakeUintegerAccessor (&Ngpon2OltTrafficMonitor::m_monitorOffset),
                   MakeUintegerChecker<uint32_t> ())
  ;
  return tid;
}
TypeId
Ngpon2OltTrafficMonitor::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OltTrafficMonitor::Ngpon2OltTrafficMonitor ()
  : m_monitorFlag(false), 
    m_dlRxByteAll(0), m_dlRxPacketAll(0), m_dlRxTotalByteAll(0), m_dlRxTotalPacketAll(0), 
    m_dlTxByteAll(0), m_dlTxPacketAll(0), m_dlTxTotalByteAll(0), m_dlTxTotalPacketAll(0), 
    m_ulRxBurstByteAll(0), m_ulRxBurstPacketAll(0), m_ulRxBurstTotalByteAll(0), m_ulRxBurstTotalPacketAll(0), 
    m_ulRxSduByteAll(0), m_ulRxSduPacketAll(0), m_ulRxSduTotalByteAll(0), m_ulRxSduTotalPacketAll(0) 
{
  m_dlRxByteXgem.clear();
  m_dlRxPacketXgem.clear();
  m_dlRxByteOnu.clear();
  m_dlRxPacketOnu.clear();
  m_dlRxTotalByteXgem.clear();
  m_dlRxTotalPacketXgem.clear();
  m_dlRxTotalByteOnu.clear();
  m_dlRxTotalPacketOnu.clear();

  m_dlTxByteChannel.clear();
  m_dlTxPacketChannel.clear();
  m_dlTxByteXgem.clear();
  m_dlTxPacketXgem.clear();
  m_dlTxByteOnu.clear();
  m_dlTxPacketOnu.clear();
  m_dlTxTotalByteChannel.clear();
  m_dlTxTotalPacketChannel.clear();
  m_dlTxTotalByteXgem.clear();
  m_dlTxTotalPacketXgem.clear();
  m_dlTxTotalByteOnu.clear();
  m_dlTxTotalPacketOnu.clear();

  m_ulRxBurstByteChannel.clear();
  m_ulRxBurstPacketChannel.clear();
  m_ulRxBurstByteOnu.clear();
  m_ulRxBurstPacketOnu.clear();
  m_ulRxBurstTotalByteChannel.clear();
  m_ulRxBurstTotalPacketChannel.clear();
  m_ulRxBurstTotalByteOnu.clear();
  m_ulRxBurstTotalPacketOnu.clear();

  m_ulRxSduByteChannel.clear();
  m_ulRxSduPacketChannel.clear();
  m_ulRxSduByteTcont.clear();
  m_ulRxSduPacketTcont.clear();
  m_ulRxSduByteOnu.clear();
  m_ulRxSduPacketOnu.clear();
  m_ulRxSduTotalByteChannel.clear();
  m_ulRxSduTotalPacketChannel.clear();
  m_ulRxSduTotalByteTcont.clear();
  m_ulRxSduTotalPacketTcont.clear();
  m_ulRxSduTotalByteOnu.clear();
  m_ulRxSduTotalPacketOnu.clear();
}
Ngpon2OltTrafficMonitor::~Ngpon2OltTrafficMonitor ()
{
}

bool 
Ngpon2OltTrafficMonitor::GetMonitorFlag ()
{
  return m_monitorFlag;
}

void 
Ngpon2OltTrafficMonitor::SetOutputFilename (std::string outputFilename)
{
  m_outputFilename = outputFilename;
}

void 
Ngpon2OltTrafficMonitor::StartMonitor ()
{
  m_monitorFlag = true;
  InitializeStatsFile ();
  Simulator::Schedule (NanoSeconds(m_monitorOffset), &Ngpon2OltTrafficMonitor::GetStatsPeriodically, this);
}

void 
Ngpon2OltTrafficMonitor::AddChannelForMonitor (uint8_t numChannel)
{
  for(uint8_t chId = 0; chId < numChannel; chId++)
  {
    m_dlTxByteChannel.insert(std::make_pair(chId, 0));
    m_dlTxPacketChannel.insert(std::make_pair(chId, 0));
    m_dlTxTotalByteChannel.insert(std::make_pair(chId, 0));
    m_dlTxTotalPacketChannel.insert(std::make_pair(chId, 0));
    
    m_ulRxBurstByteChannel.insert(std::make_pair(chId, 0));
    m_ulRxBurstPacketChannel.insert(std::make_pair(chId, 0));
    m_ulRxBurstTotalByteChannel.insert(std::make_pair(chId, 0));
    m_ulRxBurstTotalPacketChannel.insert(std::make_pair(chId, 0));
    m_ulRxSduByteChannel.insert(std::make_pair(chId, 0));
    m_ulRxSduPacketChannel.insert(std::make_pair(chId, 0));
    m_ulRxSduTotalByteChannel.insert(std::make_pair(chId, 0));
    m_ulRxSduTotalPacketChannel.insert(std::make_pair(chId, 0));
  }
}

void 
Ngpon2OltTrafficMonitor::AddDsConnectionForMonitor (uint16_t xgemPort, uint16_t onuId)
{
  m_dlRxByteXgem.insert(std::make_pair(xgemPort, 0));
  m_dlRxPacketXgem.insert(std::make_pair(xgemPort, 0));
  m_dlRxByteOnu.insert(std::make_pair(onuId, 0));
  m_dlRxPacketOnu.insert(std::make_pair(onuId, 0));
  
  m_dlRxTotalByteXgem.insert(std::make_pair(xgemPort, 0));
  m_dlRxTotalPacketXgem.insert(std::make_pair(xgemPort, 0));
  m_dlRxTotalByteOnu.insert(std::make_pair(onuId, 0));
  m_dlRxTotalPacketOnu.insert(std::make_pair(onuId, 0));

  m_dlTxByteXgem.insert(std::make_pair(xgemPort, 0));
  m_dlTxPacketXgem.insert(std::make_pair(xgemPort, 0));
  m_dlTxByteOnu.insert(std::make_pair(onuId, 0));
  m_dlTxPacketOnu.insert(std::make_pair(onuId, 0));
  
  m_dlTxTotalByteXgem.insert(std::make_pair(xgemPort, 0));
  m_dlTxTotalPacketXgem.insert(std::make_pair(xgemPort, 0));
  m_dlTxTotalByteOnu.insert(std::make_pair(onuId, 0));
  m_dlTxTotalPacketOnu.insert(std::make_pair(onuId, 0));
}

void 
Ngpon2OltTrafficMonitor::AddUsConnectionForMonitor (uint16_t allocId, uint16_t onuId)
{
  m_ulRxBurstByteOnu.insert(std::make_pair(onuId, 0));
  m_ulRxBurstPacketOnu.insert(std::make_pair(onuId, 0));
  
  m_ulRxBurstTotalByteOnu.insert(std::make_pair(onuId, 0));
  m_ulRxBurstTotalPacketOnu.insert(std::make_pair(onuId, 0));
  
  m_ulRxSduByteTcont.insert(std::make_pair(allocId, 0));
  m_ulRxSduPacketTcont.insert(std::make_pair(allocId, 0));
  m_ulRxSduByteOnu.insert(std::make_pair(onuId, 0));
  m_ulRxSduPacketOnu.insert(std::make_pair(onuId, 0));
  
  m_ulRxSduTotalByteTcont.insert(std::make_pair(allocId, 0));
  m_ulRxSduTotalPacketTcont.insert(std::make_pair(allocId, 0));
  m_ulRxSduTotalByteOnu.insert(std::make_pair(onuId, 0));
  m_ulRxSduTotalPacketOnu.insert(std::make_pair(onuId, 0));
}

void 
Ngpon2OltTrafficMonitor::MonitorDlRx (uint16_t xgemPort, uint16_t onuId, uint32_t size)
{
  m_dlRxByteAll += size;
  m_dlRxPacketAll += 1;
  
  m_dlRxByteXgem[xgemPort] += size;
  m_dlRxPacketXgem[xgemPort] += 1;
  m_dlRxByteOnu[onuId] += size;
  m_dlRxPacketOnu[onuId] += 1;
}

void 
Ngpon2OltTrafficMonitor::MonitorDlTxChannel (uint8_t channelId, uint32_t size)
{
  m_dlTxByteAll += size;
  m_dlTxPacketAll += 1;
  
  m_dlTxByteChannel[channelId] += size;
  m_dlTxPacketChannel[channelId] += 1;
}

void 
Ngpon2OltTrafficMonitor::MonitorDlTxXgem (uint16_t xgemPort, uint16_t onuId, uint32_t size)
{
  m_dlTxByteXgem[xgemPort] += size;
  m_dlTxPacketXgem[xgemPort] += 1;
  m_dlTxByteOnu[onuId] += size;
  m_dlTxPacketOnu[onuId] += 1;
}

void 
Ngpon2OltTrafficMonitor::MonitorUlRxBurst (uint8_t channelId, uint16_t onuId, uint32_t size)
{
  m_ulRxBurstByteAll += size;
  m_ulRxBurstPacketAll += 1;
  m_ulRxBurstByteChannel[channelId] += size;
  m_ulRxBurstPacketChannel[channelId] += 1;
  m_ulRxBurstByteOnu[onuId] += size;
  m_ulRxBurstPacketOnu[onuId] += 1;
}

void 
Ngpon2OltTrafficMonitor::MonitorUlRxSdu (uint8_t channelId, uint16_t allocId, uint16_t onuId, uint32_t size)
{
  m_ulRxSduByteAll += size;
  m_ulRxSduPacketAll += 1;
  m_ulRxSduByteChannel[channelId] += size;
  m_ulRxSduPacketChannel[channelId] += 1;
  m_ulRxSduByteTcont[allocId] += size;
  m_ulRxSduPacketTcont[allocId] += 1;
  m_ulRxSduByteOnu[onuId] += size;
  m_ulRxSduPacketOnu[onuId] += 1;
}

void 
Ngpon2OltTrafficMonitor::GetStatsPeriodically ()
{
  UpdateTotalValue ();
  
  // DL Rx
  OutputStats("DlRxAll", m_dlRxByteAll, m_dlRxPacketAll, m_dlRxTotalByteAll, m_dlRxTotalPacketAll);
  OutputStats("DlRxXgem", m_dlRxByteXgem, m_dlRxPacketXgem, m_dlRxTotalByteXgem, m_dlRxTotalPacketXgem);
  OutputStats("DlRxOnu", m_dlRxByteOnu, m_dlRxPacketOnu, m_dlRxTotalByteOnu, m_dlRxTotalPacketOnu);
  
  // DL Tx
  OutputStats("DlTxAll", m_dlTxByteAll, m_dlTxPacketAll, m_dlTxTotalByteAll, m_dlTxTotalPacketAll);
  OutputStats("DlTxChannel", m_dlTxByteChannel, m_dlTxPacketChannel, m_dlTxTotalByteChannel, m_dlTxTotalPacketChannel);
  OutputStats("DlTxXgem", m_dlTxByteXgem, m_dlTxPacketXgem, m_dlTxTotalByteXgem, m_dlTxTotalPacketXgem);
  OutputStats("DlTxOnu", m_dlTxByteOnu, m_dlTxPacketOnu, m_dlTxTotalByteOnu, m_dlTxTotalPacketOnu);
  
  // UL Rx (usBurst)
  OutputStats("UlRxBurstAll", m_ulRxBurstByteAll, m_ulRxBurstPacketAll, m_ulRxBurstTotalByteAll, m_ulRxBurstTotalPacketAll);
  OutputStats("UlRxBurstChannel", m_ulRxBurstByteChannel, m_ulRxBurstPacketChannel, m_ulRxBurstTotalByteChannel, m_ulRxBurstTotalPacketChannel);
  OutputStats("UlRxBurstOnu", m_ulRxBurstByteOnu, m_ulRxBurstPacketOnu, m_ulRxBurstTotalByteOnu, m_ulRxBurstTotalPacketOnu);
  
  // UL Rx (Sdu)
  OutputStats("UlRxSduAll", m_ulRxSduByteAll, m_ulRxSduPacketAll, m_ulRxSduTotalByteAll, m_ulRxSduTotalPacketAll);
  OutputStats("UlRxSduChannel", m_ulRxSduByteChannel, m_ulRxSduPacketChannel, m_ulRxSduTotalByteChannel, m_ulRxSduTotalPacketChannel);
  OutputStats("UlRxSduTcont", m_ulRxSduByteTcont, m_ulRxSduPacketTcont, m_ulRxSduTotalByteTcont, m_ulRxSduTotalPacketTcont);
  OutputStats("UlRxSduOnu", m_ulRxSduByteOnu, m_ulRxSduPacketOnu, m_ulRxSduTotalByteOnu, m_ulRxSduTotalPacketOnu);
  
  UpdateCycleValue ();
  Simulator::Schedule (NanoSeconds(m_monitorInterval), &Ngpon2OltTrafficMonitor::GetStatsPeriodically, this);
}

void 
Ngpon2OltTrafficMonitor::OutputStats (std::string str, const uint64_t& byte, const uint64_t& packet, const uint64_t& totalByte, const uint64_t& totalPacket)
{
  double bps = byte * 8 / ((double)m_monitorInterval / 1000000000);
  double pps = packet   / ((double)m_monitorInterval / 1000000000);
  
  char filename[256];
  sprintf(filename, "%sOlt%s.txt", m_outputFilename.c_str(), str.c_str());
  std::ofstream ofs(filename, std::ios::out | std::ios::app);
  ofs << Simulator::Now().GetNanoSeconds() << "\t" << byte << "\t" << packet << "\t" << bps << "\t" << pps << "\t" << totalByte << "\t" << totalPacket << std::endl;
}

void 
Ngpon2OltTrafficMonitor::OutputStats (std::string str, const std::map<uint8_t, uint64_t>& byte, const std::map<uint8_t, uint64_t>& packet, const std::map<uint8_t, uint64_t>& totalByte, const std::map<uint8_t, uint64_t>& totalPacket)
{
  char filename[256];
  sprintf(filename, "%sOlt%sByte.txt", m_outputFilename.c_str(), str.c_str());
  std::ofstream ofsByte(filename, std::ios::out | std::ios::app);
  ofsByte << Simulator::Now().GetNanoSeconds();
  for(std::map<uint8_t, uint64_t>::const_iterator it = byte.begin(); it != byte.end(); ++it)
  {
    ofsByte << "\t" << (*it).second;
  }
  ofsByte << std::endl;
  
  sprintf(filename, "%sOlt%sPacket.txt", m_outputFilename.c_str(), str.c_str());
  std::ofstream ofsPacket(filename, std::ios::out | std::ios::app);
  ofsPacket << Simulator::Now().GetNanoSeconds();
  for(std::map<uint8_t, uint64_t>::const_iterator it = packet.begin(); it != packet.end(); ++it)
  {
    ofsPacket << "\t" << (*it).second;
  }
  ofsPacket << std::endl;
  
  sprintf(filename, "%sOlt%sBps.txt", m_outputFilename.c_str(), str.c_str());
  std::ofstream ofsBps(filename, std::ios::out | std::ios::app);
  ofsBps << Simulator::Now().GetNanoSeconds();
  for(std::map<uint8_t, uint64_t>::const_iterator it = byte.begin(); it != byte.end(); ++it)
  {
    double bps = (*it).second * 8 / ((double)m_monitorInterval / 1000000000);
    ofsBps << "\t" << bps;
  }
  ofsBps << std::endl;
  
  sprintf(filename, "%sOlt%sPps.txt", m_outputFilename.c_str(), str.c_str());
  std::ofstream ofsPps(filename, std::ios::out | std::ios::app);
  ofsPps << Simulator::Now().GetNanoSeconds();
  for(std::map<uint8_t, uint64_t>::const_iterator it = packet.begin(); it != packet.end(); ++it)
  {
    double pps = (*it).second / ((double)m_monitorInterval / 1000000000);
    ofsPps << "\t" << pps;
  }
  ofsPps << std::endl;
  
  sprintf(filename, "%sOlt%sTotalByte.txt", m_outputFilename.c_str(), str.c_str());
  std::ofstream ofsTotalByte(filename, std::ios::out | std::ios::app);
  ofsTotalByte << Simulator::Now().GetNanoSeconds();
  for(std::map<uint8_t, uint64_t>::const_iterator it = totalByte.begin(); it != totalByte.end(); ++it)
  {
    ofsTotalByte << "\t" << (*it).second;
  }
  ofsTotalByte << std::endl;
  
  sprintf(filename, "%sOlt%sTotalPacket.txt", m_outputFilename.c_str(), str.c_str());
  std::ofstream ofsTotalPacket(filename, std::ios::out | std::ios::app);
  ofsTotalPacket << Simulator::Now().GetNanoSeconds();
  for(std::map<uint8_t, uint64_t>::const_iterator it = totalPacket.begin(); it != totalPacket.end(); ++it)
  {
    ofsTotalPacket << "\t" << (*it).second;
  }
  ofsTotalPacket << std::endl;
}

void 
Ngpon2OltTrafficMonitor::OutputStats (std::string str, const std::map<uint16_t, uint64_t>& byte, const std::map<uint16_t, uint64_t>& packet, const std::map<uint16_t, uint64_t>& totalByte, const std::map<uint16_t, uint64_t>& totalPacket)
{
  char filename[256];
  sprintf(filename, "%sOlt%sByte.txt", m_outputFilename.c_str(), str.c_str());
  std::ofstream ofsByte(filename, std::ios::out | std::ios::app);
  ofsByte << Simulator::Now().GetNanoSeconds();
  for(std::map<uint16_t, uint64_t>::const_iterator it = byte.begin(); it != byte.end(); ++it)
  {
    ofsByte << "\t" << (*it).second;
  }
  ofsByte << std::endl;
  
  sprintf(filename, "%sOlt%sPacket.txt", m_outputFilename.c_str(), str.c_str());
  std::ofstream ofsPacket(filename, std::ios::out | std::ios::app);
  ofsPacket << Simulator::Now().GetNanoSeconds();
  for(std::map<uint16_t, uint64_t>::const_iterator it = packet.begin(); it != packet.end(); ++it)
  {
    ofsPacket << "\t" << (*it).second;
  }
  ofsPacket << std::endl;
  
  sprintf(filename, "%sOlt%sBps.txt", m_outputFilename.c_str(), str.c_str());
  std::ofstream ofsBps(filename, std::ios::out | std::ios::app);
  ofsBps << Simulator::Now().GetNanoSeconds();
  for(std::map<uint16_t, uint64_t>::const_iterator it = byte.begin(); it != byte.end(); ++it)
  {
    double bps = (*it).second * 8 / ((double)m_monitorInterval / 1000000000);
    ofsBps << "\t" << bps;
  }
  ofsBps << std::endl;
  
  sprintf(filename, "%sOlt%sPps.txt", m_outputFilename.c_str(), str.c_str());
  std::ofstream ofsPps(filename, std::ios::out | std::ios::app);
  ofsPps << Simulator::Now().GetNanoSeconds();
  for(std::map<uint16_t, uint64_t>::const_iterator it = packet.begin(); it != packet.end(); ++it)
  {
    double pps = (*it).second / ((double)m_monitorInterval / 1000000000);
    ofsPps << "\t" << pps;
  }
  ofsPps << std::endl;
  
  sprintf(filename, "%sOlt%sTotalByte.txt", m_outputFilename.c_str(), str.c_str());
  std::ofstream ofsTotalByte(filename, std::ios::out | std::ios::app);
  ofsTotalByte << Simulator::Now().GetNanoSeconds();
  for(std::map<uint16_t, uint64_t>::const_iterator it = totalByte.begin(); it != totalByte.end(); ++it)
  {
    ofsTotalByte << "\t" << (*it).second;
  }
  ofsTotalByte << std::endl;
  
  sprintf(filename, "%sOlt%sTotalPacket.txt", m_outputFilename.c_str(), str.c_str());
  std::ofstream ofsTotalPacket(filename, std::ios::out | std::ios::app);
  ofsTotalPacket << Simulator::Now().GetNanoSeconds();
  for(std::map<uint16_t, uint64_t>::const_iterator it = totalPacket.begin(); it != totalPacket.end(); ++it)
  {
    ofsTotalPacket << "\t" << (*it).second;
  }
  ofsTotalPacket << std::endl;
}

void 
Ngpon2OltTrafficMonitor::UpdateTotalValue ()
{
  m_dlRxTotalByteAll += m_dlRxByteAll;
  m_dlRxTotalPacketAll += m_dlRxPacketAll;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlRxTotalByteXgem.begin(); it != m_dlRxTotalByteXgem.end(); ++it) m_dlRxTotalByteXgem[(*it).first] += m_dlRxByteXgem[(*it).first];
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlRxTotalPacketXgem.begin(); it != m_dlRxTotalPacketXgem.end(); ++it) m_dlRxTotalPacketXgem[(*it).first] += m_dlRxPacketXgem[(*it).first];
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlRxTotalByteOnu.begin(); it != m_dlRxTotalByteOnu.end(); ++it) m_dlRxTotalByteOnu[(*it).first] += m_dlRxByteOnu[(*it).first];
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlRxTotalPacketOnu.begin(); it != m_dlRxTotalPacketOnu.end(); ++it) m_dlRxTotalPacketOnu[(*it).first] += m_dlRxPacketOnu[(*it).first];
  
  m_dlTxTotalByteAll += m_dlTxByteAll;
  m_dlTxTotalPacketAll += m_dlTxPacketAll;
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_dlTxTotalByteChannel.begin(); it != m_dlTxTotalByteChannel.end(); ++it) m_dlTxTotalByteChannel[(*it).first] += m_dlTxByteChannel[(*it).first];
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_dlTxTotalPacketChannel.begin(); it != m_dlTxTotalPacketChannel.end(); ++it) m_dlTxTotalPacketChannel[(*it).first] += m_dlTxPacketChannel[(*it).first];
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlTxTotalByteXgem.begin(); it != m_dlTxTotalByteXgem.end(); ++it) m_dlTxTotalByteXgem[(*it).first] += m_dlTxByteXgem[(*it).first];
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlTxTotalPacketXgem.begin(); it != m_dlTxTotalPacketXgem.end(); ++it) m_dlTxTotalPacketXgem[(*it).first] += m_dlTxPacketXgem[(*it).first];
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlTxTotalByteOnu.begin(); it != m_dlTxTotalByteOnu.end(); ++it) m_dlTxTotalByteOnu[(*it).first] += m_dlTxByteOnu[(*it).first];
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlTxTotalPacketOnu.begin(); it != m_dlTxTotalPacketOnu.end(); ++it) m_dlTxTotalPacketOnu[(*it).first] += m_dlTxPacketOnu[(*it).first];
  
  m_ulRxBurstTotalByteAll += m_ulRxBurstByteAll;
  m_ulRxBurstTotalPacketAll += m_ulRxBurstPacketAll;
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_ulRxBurstTotalByteChannel.begin(); it != m_ulRxBurstTotalByteChannel.end(); ++it) m_ulRxBurstTotalByteChannel[(*it).first] += m_ulRxBurstByteChannel[(*it).first];
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_ulRxBurstTotalPacketChannel.begin(); it != m_ulRxBurstTotalPacketChannel.end(); ++it) m_ulRxBurstTotalPacketChannel[(*it).first] += m_ulRxBurstPacketChannel[(*it).first];
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_ulRxBurstTotalByteOnu.begin(); it != m_ulRxBurstTotalByteOnu.end(); ++it) m_ulRxBurstTotalByteOnu[(*it).first] += m_ulRxBurstByteOnu[(*it).first];
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_ulRxBurstTotalPacketOnu.begin(); it != m_ulRxBurstTotalPacketOnu.end(); ++it) m_ulRxBurstTotalPacketOnu[(*it).first] += m_ulRxBurstPacketOnu[(*it).first];
  
  m_ulRxSduTotalByteAll += m_ulRxSduByteAll;
  m_ulRxSduTotalPacketAll += m_ulRxSduPacketAll;
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_ulRxSduTotalByteChannel.begin(); it != m_ulRxSduTotalByteChannel.end(); ++it) m_ulRxSduTotalByteChannel[(*it).first] += m_ulRxSduByteChannel[(*it).first];
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_ulRxSduTotalPacketChannel.begin(); it != m_ulRxSduTotalPacketChannel.end(); ++it) m_ulRxSduTotalPacketChannel[(*it).first] += m_ulRxSduPacketChannel[(*it).first];
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_ulRxSduTotalByteTcont.begin(); it != m_ulRxSduTotalByteTcont.end(); ++it) m_ulRxSduTotalByteTcont[(*it).first] += m_ulRxSduByteTcont[(*it).first];
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_ulRxSduTotalPacketTcont.begin(); it != m_ulRxSduTotalPacketTcont.end(); ++it) m_ulRxSduTotalPacketTcont[(*it).first] += m_ulRxSduPacketTcont[(*it).first];
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_ulRxSduTotalByteOnu.begin(); it != m_ulRxSduTotalByteOnu.end(); ++it) m_ulRxSduTotalByteOnu[(*it).first] += m_ulRxSduByteOnu[(*it).first];
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_ulRxSduTotalPacketOnu.begin(); it != m_ulRxSduTotalPacketOnu.end(); ++it) m_ulRxSduTotalPacketOnu[(*it).first] += m_ulRxSduPacketOnu[(*it).first];
}

void 
Ngpon2OltTrafficMonitor::UpdateCycleValue ()
{
  m_dlRxByteAll = 0;
  m_dlRxPacketAll = 0;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlRxByteXgem.begin(); it != m_dlRxByteXgem.end(); ++it) m_dlRxByteXgem[(*it).first] = 0;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlRxPacketXgem.begin(); it != m_dlRxPacketXgem.end(); ++it) m_dlRxPacketXgem[(*it).first] = 0;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlRxByteOnu.begin(); it != m_dlRxByteOnu.end(); ++it) m_dlRxByteOnu[(*it).first] = 0;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlRxPacketOnu.begin(); it != m_dlRxPacketOnu.end(); ++it) m_dlRxPacketOnu[(*it).first] = 0;
  
  m_dlTxByteAll = 0;
  m_dlTxPacketAll = 0;
  
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_dlTxByteChannel.begin(); it != m_dlTxByteChannel.end(); ++it) m_dlTxByteChannel[(*it).first] = 0;
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_dlTxPacketChannel.begin(); it != m_dlTxPacketChannel.end(); ++it) m_dlTxPacketChannel[(*it).first] = 0;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlTxByteXgem.begin(); it != m_dlTxByteXgem.end(); ++it) m_dlTxByteXgem[(*it).first] = 0;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlTxPacketXgem.begin(); it != m_dlTxPacketXgem.end(); ++it) m_dlTxPacketXgem[(*it).first] = 0;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlTxByteOnu.begin(); it != m_dlTxByteOnu.end(); ++it) m_dlTxByteOnu[(*it).first] = 0;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlTxPacketOnu.begin(); it != m_dlTxPacketOnu.end(); ++it) m_dlTxPacketOnu[(*it).first] = 0;
  
  m_ulRxBurstByteAll = 0;
  m_ulRxBurstPacketAll = 0;
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_ulRxBurstByteChannel.begin(); it != m_ulRxBurstByteChannel.end(); ++it) m_ulRxBurstByteChannel[(*it).first] = 0;
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_ulRxBurstPacketChannel.begin(); it != m_ulRxBurstPacketChannel.end(); ++it) m_ulRxBurstPacketChannel[(*it).first] = 0;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_ulRxBurstByteOnu.begin(); it != m_ulRxBurstByteOnu.end(); ++it) m_ulRxBurstByteOnu[(*it).first] = 0;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_ulRxBurstPacketOnu.begin(); it != m_ulRxBurstPacketOnu.end(); ++it) m_ulRxBurstPacketOnu[(*it).first] = 0;
  
  m_ulRxSduByteAll = 0;
  m_ulRxSduPacketAll = 0;
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_ulRxSduByteChannel.begin(); it != m_ulRxSduByteChannel.end(); ++it) m_ulRxSduByteChannel[(*it).first] = 0;
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_ulRxSduPacketChannel.begin(); it != m_ulRxSduPacketChannel.end(); ++it) m_ulRxSduPacketChannel[(*it).first] = 0;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_ulRxSduByteTcont.begin(); it != m_ulRxSduByteTcont.end(); ++it) m_ulRxSduByteTcont[(*it).first] = 0;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_ulRxSduPacketTcont.begin(); it != m_ulRxSduPacketTcont.end(); ++it) m_ulRxSduPacketTcont[(*it).first] = 0;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_ulRxSduByteOnu.begin(); it != m_ulRxSduByteOnu.end(); ++it) m_ulRxSduByteOnu[(*it).first] = 0;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_ulRxSduPacketOnu.begin(); it != m_ulRxSduPacketOnu.end(); ++it) m_ulRxSduPacketOnu[(*it).first] = 0;
}

void 
Ngpon2OltTrafficMonitor::InitializeStatsFile ()
{
  // DL Rx
  InitializeStatsFileValue ("DlRxAll");
  InitializeStatsFileMap ("DlRxXgemByte", m_dlRxByteXgem);
  InitializeStatsFileMap ("DlRxXgemPacket", m_dlRxPacketXgem);
  InitializeStatsFileMap ("DlRxXgemBps", m_dlRxByteXgem);
  InitializeStatsFileMap ("DlRxXgemPps", m_dlRxPacketXgem);
  InitializeStatsFileMap ("DlRxXgemTotalByte", m_dlRxTotalByteXgem);
  InitializeStatsFileMap ("DlRxXgemTotalPacket", m_dlRxTotalPacketXgem);
  InitializeStatsFileMap ("DlRxOnuByte", m_dlRxByteOnu);
  InitializeStatsFileMap ("DlRxOnuPacket", m_dlRxPacketOnu);
  InitializeStatsFileMap ("DlRxOnuBps", m_dlRxByteOnu);
  InitializeStatsFileMap ("DlRxOnuPps", m_dlRxPacketOnu);
  InitializeStatsFileMap ("DlRxOnuTotalByte", m_dlRxTotalByteOnu);
  InitializeStatsFileMap ("DlRxOnuTotalPacket", m_dlRxTotalPacketOnu);
  
  // DL Tx
  InitializeStatsFileValue ("DlTxAll");
  InitializeStatsFileMap ("DlTxChannelByte", m_dlTxByteChannel);
  InitializeStatsFileMap ("DlTxChannelPacket", m_dlTxPacketChannel);
  InitializeStatsFileMap ("DlTxChannelBps", m_dlTxByteChannel);
  InitializeStatsFileMap ("DlTxChannelPps", m_dlTxPacketChannel);
  InitializeStatsFileMap ("DlTxChannelTotalByte", m_dlTxTotalByteChannel);
  InitializeStatsFileMap ("DlTxChannelTotalPacket", m_dlTxTotalPacketChannel);
  InitializeStatsFileMap ("DlTxXgemByte", m_dlTxByteXgem);
  InitializeStatsFileMap ("DlTxXgemPacket", m_dlTxPacketXgem);
  InitializeStatsFileMap ("DlTxXgemBps", m_dlTxByteXgem);
  InitializeStatsFileMap ("DlTxXgemPps", m_dlTxPacketXgem);
  InitializeStatsFileMap ("DlTxXgemTotalByte", m_dlTxTotalByteXgem);
  InitializeStatsFileMap ("DlTxXgemTotalPacket", m_dlTxTotalPacketXgem);
  InitializeStatsFileMap ("DlTxOnuByte", m_dlTxByteOnu);
  InitializeStatsFileMap ("DlTxOnuPacket", m_dlTxPacketOnu);
  InitializeStatsFileMap ("DlTxOnuBps", m_dlTxByteOnu);
  InitializeStatsFileMap ("DlTxOnuPps", m_dlTxPacketOnu);
  InitializeStatsFileMap ("DlTxOnuTotalByte", m_dlTxTotalByteOnu);
  InitializeStatsFileMap ("DlTxOnuTotalPacket", m_dlTxTotalPacketOnu);
  
  // UL Rx (usBurst)
  InitializeStatsFileValue ("UlRxBurstAll");
  InitializeStatsFileMap ("UlRxBurstChannelByte", m_ulRxBurstByteChannel);
  InitializeStatsFileMap ("UlRxBurstChannelPacket", m_ulRxBurstPacketChannel);
  InitializeStatsFileMap ("UlRxBurstChannelBps", m_ulRxBurstByteChannel);
  InitializeStatsFileMap ("UlRxBurstChannelPps", m_ulRxBurstPacketChannel);
  InitializeStatsFileMap ("UlRxBurstChannelTotalByte", m_ulRxBurstTotalByteChannel);
  InitializeStatsFileMap ("UlRxBurstChannelTotalPacket", m_ulRxBurstTotalPacketChannel);
  InitializeStatsFileMap ("UlRxBurstOnuByte", m_ulRxBurstByteOnu);
  InitializeStatsFileMap ("UlRxBurstOnuPacket", m_ulRxBurstPacketOnu);
  InitializeStatsFileMap ("UlRxBurstOnuBps", m_ulRxBurstByteOnu);
  InitializeStatsFileMap ("UlRxBurstOnuPps", m_ulRxBurstPacketOnu);
  InitializeStatsFileMap ("UlRxBurstOnuTotalByte", m_ulRxBurstTotalByteOnu);
  InitializeStatsFileMap ("UlRxBurstOnuTotalPacket", m_ulRxBurstTotalPacketOnu);
  
  // UL Rx (Sdu)
  InitializeStatsFileValue ("UlRxSduAll");
  InitializeStatsFileMap ("UlRxSduChannelByte", m_ulRxSduByteChannel);
  InitializeStatsFileMap ("UlRxSduChannelPacket", m_ulRxSduPacketChannel);
  InitializeStatsFileMap ("UlRxSduChannelBps", m_ulRxSduByteChannel);
  InitializeStatsFileMap ("UlRxSduChannelPps", m_ulRxSduPacketChannel);
  InitializeStatsFileMap ("UlRxSduChannelTotalByte", m_ulRxSduTotalByteChannel);
  InitializeStatsFileMap ("UlRxSduChannelTotalPacket", m_ulRxSduTotalPacketChannel);
  InitializeStatsFileMap ("UlRxSduTcontByte", m_ulRxSduByteTcont);
  InitializeStatsFileMap ("UlRxSduTcontPacket", m_ulRxSduPacketTcont);
  InitializeStatsFileMap ("UlRxSduTcontBps", m_ulRxSduByteTcont);
  InitializeStatsFileMap ("UlRxSduTcontPps", m_ulRxSduPacketTcont);
  InitializeStatsFileMap ("UlRxSduTcontTotalByte", m_ulRxSduTotalByteTcont);
  InitializeStatsFileMap ("UlRxSduTcontTotalPacket", m_ulRxSduTotalPacketTcont);
  InitializeStatsFileMap ("UlRxSduOnuByte", m_ulRxSduByteOnu);
  InitializeStatsFileMap ("UlRxSduOnuPacket", m_ulRxSduPacketOnu);
  InitializeStatsFileMap ("UlRxSduOnuBps", m_ulRxSduByteOnu);
  InitializeStatsFileMap ("UlRxSduOnuPps", m_ulRxSduPacketOnu);
  InitializeStatsFileMap ("UlRxSduOnuTotalByte", m_ulRxSduTotalByteOnu);
  InitializeStatsFileMap ("UlRxSduOnuTotalPacket", m_ulRxSduTotalPacketOnu);
}

void 
Ngpon2OltTrafficMonitor::InitializeStatsFileValue (std::string outputFilename)
{
  char filename[256];
  sprintf(filename, "%sOlt%s.txt", m_outputFilename.c_str(), outputFilename.c_str());
  std::ofstream ofs;
  ofs.open(filename);
  ofs << "time[ns]\tbytes\tpackets\tbps\tpps\ttotalBytes\ttotalPackets" << std::endl;
  ofs.close();
}

void 
Ngpon2OltTrafficMonitor::InitializeStatsFileMap (std::string outputFilename, std::map<uint8_t, uint64_t> map)
{
  char filename[256];
  sprintf(filename, "%sOlt%s.txt", m_outputFilename.c_str(), outputFilename.c_str());
  std::ofstream ofs;
  ofs.open(filename);
  ofs << "time[ns]";
  for(std::map<uint8_t, uint64_t>::const_iterator it = map.begin(); it != map.end(); ++it) ofs << "\t" << (uint16_t)(*it).first;
  ofs << std::endl;
  ofs.close();
}

void 
Ngpon2OltTrafficMonitor::InitializeStatsFileMap (std::string outputFilename, std::map<uint16_t, uint64_t> map)
{
  char filename[256];
  sprintf(filename, "%sOlt%s.txt", m_outputFilename.c_str(), outputFilename.c_str());
  std::ofstream ofs;
  ofs.open(filename);
  ofs << "time[ns]";
  for(std::map<uint16_t, uint64_t>::const_iterator it = map.begin(); it != map.end(); ++it) ofs << "\t" << (*it).first;
  ofs << std::endl;
  ofs.close();
}

}//namespace ns3
