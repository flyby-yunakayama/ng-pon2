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

#include "ngpon2-onu-traffic-monitor.h"
#include "ngpon2-onu-net-device.h"
#include "ngpon2-channel.h"

#include <fstream>
#include <iostream>
#include <algorithm>




NS_LOG_COMPONENT_DEFINE ("Ngpon2OnuTrafficMonitor");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OnuTrafficMonitor);

TypeId 
Ngpon2OnuTrafficMonitor::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OnuTrafficMonitor")
    .SetParent<Ngpon2OnuEngine> ()
    .AddConstructor<Ngpon2OnuTrafficMonitor> ()
    .AddAttribute ("OutputFilename",
                   "Name of the file where the results will be saved.",
                   StringValue (""),
                   MakeStringAccessor (&Ngpon2OnuTrafficMonitor::SetOutputFilename),
                   MakeStringChecker ())
    .AddAttribute ("MonitorInterval",
                   "The interval of traffic monitoring.",
                   UintegerValue (1000000), // nanosecond
                   MakeUintegerAccessor (&Ngpon2OnuTrafficMonitor::m_monitorInterval),
                   MakeUintegerChecker<uint32_t> ())
  ;
  return tid;
}
TypeId
Ngpon2OnuTrafficMonitor::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OnuTrafficMonitor::Ngpon2OnuTrafficMonitor ()
  : m_monitorFlag(false), 
    m_dlRxByteAll(0), m_dlRxPacketAll(0), m_dlRxTotalByteAll(0), m_dlRxTotalPacketAll(0), 
    m_ulRxByteAll(0), m_ulRxPacketAll(0), m_ulRxTotalByteAll(0), m_ulRxTotalPacketAll(0), 
    m_ulTxByteAll(0), m_ulTxPacketAll(0), m_ulTxTotalByteAll(0), m_ulTxTotalPacketAll(0) 
{
  // DL Rx
  m_dlRxByteChannel.clear();
  m_dlRxPacketChannel.clear();
  m_dlRxByteXgem.clear();
  m_dlRxPacketXgem.clear();
 
  m_dlRxTotalByteChannel.clear();
  m_dlRxTotalPacketChannel.clear();
  m_dlRxTotalByteXgem.clear();
  m_dlRxTotalPacketXgem.clear();

  // UL Rx
  m_ulRxByteTcont.clear();
  m_ulRxPacketTcont.clear();
  m_ulRxTotalByteTcont.clear();
  m_ulRxTotalPacketTcont.clear();

  // UL Tx (usBurst)
  m_ulTxByteChannel.clear();
  m_ulTxPacketChannel.clear();
  m_ulTxTotalByteChannel.clear();
  m_ulTxTotalPacketChannel.clear();
}
Ngpon2OnuTrafficMonitor::~Ngpon2OnuTrafficMonitor ()
{
}

bool 
Ngpon2OnuTrafficMonitor::GetMonitorFlag ()
{
  return m_monitorFlag;
}

void 
Ngpon2OnuTrafficMonitor::SetOutputFilename (std::string outputFilename)
{
  m_outputFilename = outputFilename;
}

void 
Ngpon2OnuTrafficMonitor::StartMonitor ()
{
  m_monitorFlag = true;
  InitializeStatsFile ();
  Simulator::Schedule (NanoSeconds(m_monitorInterval), &Ngpon2OnuTrafficMonitor::GetStatsPeriodically, this);
}

void 
Ngpon2OnuTrafficMonitor::AddChannelForMonitor (uint8_t numChannel)
{
  for(uint8_t chId = 0; chId < numChannel; chId++)
  {
    m_dlRxByteChannel.insert(std::make_pair(chId, 0));
    m_dlRxPacketChannel.insert(std::make_pair(chId, 0));
    m_dlRxTotalByteChannel.insert(std::make_pair(chId, 0));
    m_dlRxTotalPacketChannel.insert(std::make_pair(chId, 0));

    m_ulTxByteChannel.insert(std::make_pair(chId, 0));
    m_ulTxPacketChannel.insert(std::make_pair(chId, 0));
    m_ulTxTotalByteChannel.insert(std::make_pair(chId, 0));
    m_ulTxTotalPacketChannel.insert(std::make_pair(chId, 0));
  }
}

void 
Ngpon2OnuTrafficMonitor::AddDsConnectionForMonitor (uint16_t xgemPort)
{
  m_dlRxByteXgem.insert(std::make_pair(xgemPort, 0));
  m_dlRxPacketXgem.insert(std::make_pair(xgemPort, 0));
  m_dlRxTotalByteXgem.insert(std::make_pair(xgemPort, 0));
  m_dlRxTotalPacketXgem.insert(std::make_pair(xgemPort, 0));

}

void 
Ngpon2OnuTrafficMonitor::AddUsConnectionForMonitor (uint16_t allocId)
{
  m_ulRxByteTcont.insert(std::make_pair(allocId, 0));
  m_ulRxPacketTcont.insert(std::make_pair(allocId, 0));
  m_ulRxTotalByteTcont.insert(std::make_pair(allocId, 0));
  m_ulRxTotalPacketTcont.insert(std::make_pair(allocId, 0));
}

void 
Ngpon2OnuTrafficMonitor::MonitorDlRxSdu (uint8_t channelId, uint16_t xgemPort, uint32_t size)
{
  m_dlRxByteAll += size;
  m_dlRxPacketAll += 1;
  
  m_dlRxByteChannel[channelId] += size;
  m_dlRxPacketChannel[channelId] += 1;
  m_dlRxByteXgem[xgemPort] += size;
  m_dlRxPacketXgem[xgemPort] += 1;
}

void 
Ngpon2OnuTrafficMonitor::MonitorUlRx (uint16_t allocId, uint32_t size)
{
  m_ulRxByteAll += size;
  m_ulRxPacketAll += 1;
  
  m_ulRxByteTcont[allocId] += size;
  m_ulRxPacketTcont[allocId] += 1;
}

void 
Ngpon2OnuTrafficMonitor::MonitorUlTx (uint8_t channelId, uint32_t size)
{
  m_ulTxByteAll += size;
  m_ulTxPacketAll += 1;
  
  m_ulTxByteChannel[channelId] += size;
  m_ulTxPacketChannel[channelId] += 1;
}

void 
Ngpon2OnuTrafficMonitor::GetStatsPeriodically ()
{
  UpdateTotalValue ();
  
  // DL Rx
  OutputStats("DlRxAll", m_dlRxByteAll, m_dlRxPacketAll, m_dlRxTotalByteAll, m_dlRxTotalPacketAll);
  OutputStats("DlRxChannel", m_dlRxByteChannel, m_dlRxPacketChannel, m_dlRxTotalByteChannel, m_dlRxTotalPacketChannel);
  OutputStats("DlRxXgem", m_dlRxByteXgem, m_dlRxPacketXgem, m_dlRxTotalByteXgem, m_dlRxTotalPacketXgem);
  
  // UL Rx
  OutputStats("UlRxAll", m_ulRxByteAll, m_ulRxPacketAll, m_ulRxTotalByteAll, m_ulRxTotalPacketAll);
  OutputStats("UlRxTcont", m_ulRxByteTcont, m_ulRxPacketTcont, m_ulRxTotalByteTcont, m_ulRxTotalPacketTcont);
  
  // UL Tx (usBurst)
  OutputStats("UlTxAll", m_ulTxByteAll, m_ulTxPacketAll, m_ulTxTotalByteAll, m_ulTxTotalPacketAll);
  OutputStats("UlTxChannel", m_ulTxByteChannel, m_ulTxPacketChannel, m_ulTxTotalByteChannel, m_ulTxTotalPacketChannel);
  
  UpdateCycleValue ();
  Simulator::Schedule (NanoSeconds(m_monitorInterval), &Ngpon2OnuTrafficMonitor::GetStatsPeriodically, this);
}

void 
Ngpon2OnuTrafficMonitor::OutputStats (std::string str, const uint64_t& byte, const uint64_t& packet, const uint64_t& totalByte, const uint64_t& totalPacket)
{
  double bps = byte * 8 / ((double)m_monitorInterval / 1000000000);
  double pps = packet   / ((double)m_monitorInterval / 1000000000);
  
  char filename[256];
  sprintf(filename, "%sOnu%d%s.txt", m_outputFilename.c_str(), m_device->GetOnuId(), str.c_str());
  std::ofstream ofs(filename, std::ios::out | std::ios::app);
  ofs << Simulator::Now().GetNanoSeconds() << "\t" << byte << "\t" << packet << "\t" << bps << "\t" << pps << "\t" << totalByte << "\t" << totalPacket << std::endl;
}

void 
Ngpon2OnuTrafficMonitor::OutputStats (std::string str, const std::map<uint8_t, uint64_t>& byte, const std::map<uint8_t, uint64_t>& packet, const std::map<uint8_t, uint64_t>& totalByte, const std::map<uint8_t, uint64_t>& totalPacket)
{
  char filename[256];
  sprintf(filename, "%sOnu%d%sByte.txt", m_outputFilename.c_str(), m_device->GetOnuId(), str.c_str());
  std::ofstream ofsByte(filename, std::ios::out | std::ios::app);
  ofsByte << Simulator::Now().GetNanoSeconds();
  for(std::map<uint8_t, uint64_t>::const_iterator it = byte.begin(); it != byte.end(); ++it)
  {
    ofsByte << "\t" << (*it).second;
  }
  ofsByte << std::endl;
  
  sprintf(filename, "%sOnu%d%sPacket.txt", m_outputFilename.c_str(), m_device->GetOnuId(), str.c_str());
  std::ofstream ofsPacket(filename, std::ios::out | std::ios::app);
  ofsPacket << Simulator::Now().GetNanoSeconds();
  for(std::map<uint8_t, uint64_t>::const_iterator it = packet.begin(); it != packet.end(); ++it)
  {
    ofsPacket << "\t" << (*it).second;
  }
  ofsPacket << std::endl;
  
  sprintf(filename, "%sOnu%d%sBps.txt", m_outputFilename.c_str(), m_device->GetOnuId(), str.c_str());
  std::ofstream ofsBps(filename, std::ios::out | std::ios::app);
  ofsBps << Simulator::Now().GetNanoSeconds();
  for(std::map<uint8_t, uint64_t>::const_iterator it = byte.begin(); it != byte.end(); ++it)
  {
    double bps = (*it).second * 8 / ((double)m_monitorInterval / 1000000000);
    ofsBps << "\t" << bps;
  }
  ofsBps << std::endl;
  
  sprintf(filename, "%sOnu%d%sPps.txt", m_outputFilename.c_str(), m_device->GetOnuId(), str.c_str());
  std::ofstream ofsPps(filename, std::ios::out | std::ios::app);
  ofsPps << Simulator::Now().GetNanoSeconds();
  for(std::map<uint8_t, uint64_t>::const_iterator it = packet.begin(); it != packet.end(); ++it)
  {
    double pps = (*it).second / ((double)m_monitorInterval / 1000000000);
    ofsPps << "\t" << pps;
  }
  ofsPps << std::endl;
  
  sprintf(filename, "%sOnu%d%sTotalByte.txt", m_outputFilename.c_str(), m_device->GetOnuId(), str.c_str());
  std::ofstream ofsTotalByte(filename, std::ios::out | std::ios::app);
  ofsTotalByte << Simulator::Now().GetNanoSeconds();
  for(std::map<uint8_t, uint64_t>::const_iterator it = totalByte.begin(); it != totalByte.end(); ++it)
  {
    ofsTotalByte << "\t" << (*it).second;
  }
  ofsTotalByte << std::endl;
  
  sprintf(filename, "%sOnu%d%sTotalPacket.txt", m_outputFilename.c_str(), m_device->GetOnuId(), str.c_str());
  std::ofstream ofsTotalPacket(filename, std::ios::out | std::ios::app);
  ofsTotalPacket << Simulator::Now().GetNanoSeconds();
  for(std::map<uint8_t, uint64_t>::const_iterator it = totalPacket.begin(); it != totalPacket.end(); ++it)
  {
    ofsTotalPacket << "\t" << (*it).second;
  }
  ofsTotalPacket << std::endl;
}

void 
Ngpon2OnuTrafficMonitor::OutputStats (std::string str, const std::map<uint16_t, uint64_t>& byte, const std::map<uint16_t, uint64_t>& packet, const std::map<uint16_t, uint64_t>& totalByte, const std::map<uint16_t, uint64_t>& totalPacket)
{
  char filename[256];
  sprintf(filename, "%sOnu%d%sByte.txt", m_outputFilename.c_str(), m_device->GetOnuId(), str.c_str());
  std::ofstream ofsByte(filename, std::ios::out | std::ios::app);
  ofsByte << Simulator::Now().GetNanoSeconds();
  for(std::map<uint16_t, uint64_t>::const_iterator it = byte.begin(); it != byte.end(); ++it)
  {
    ofsByte << "\t" << (*it).second;
  }
  ofsByte << std::endl;
  
  sprintf(filename, "%sOnu%d%sPacket.txt", m_outputFilename.c_str(), m_device->GetOnuId(), str.c_str());
  std::ofstream ofsPacket(filename, std::ios::out | std::ios::app);
  ofsPacket << Simulator::Now().GetNanoSeconds();
  for(std::map<uint16_t, uint64_t>::const_iterator it = packet.begin(); it != packet.end(); ++it)
  {
    ofsPacket << "\t" << (*it).second;
  }
  ofsPacket << std::endl;
  
  sprintf(filename, "%sOnu%d%sBps.txt", m_outputFilename.c_str(), m_device->GetOnuId(), str.c_str());
  std::ofstream ofsBps(filename, std::ios::out | std::ios::app);
  ofsBps << Simulator::Now().GetNanoSeconds();
  for(std::map<uint16_t, uint64_t>::const_iterator it = byte.begin(); it != byte.end(); ++it)
  {
    double bps = (*it).second * 8 / ((double)m_monitorInterval / 1000000000);
    ofsBps << "\t" << bps;
  }
  ofsBps << std::endl;
  
  sprintf(filename, "%sOnu%d%sPps.txt", m_outputFilename.c_str(), m_device->GetOnuId(), str.c_str());
  std::ofstream ofsPps(filename, std::ios::out | std::ios::app);
  ofsPps << Simulator::Now().GetNanoSeconds();
  for(std::map<uint16_t, uint64_t>::const_iterator it = packet.begin(); it != packet.end(); ++it)
  {
    double pps = (*it).second / ((double)m_monitorInterval / 1000000000);
    ofsPps << "\t" << pps;
  }
  ofsPps << std::endl;
  
  sprintf(filename, "%sOnu%d%sTotalByte.txt", m_outputFilename.c_str(), m_device->GetOnuId(), str.c_str());
  std::ofstream ofsTotalByte(filename, std::ios::out | std::ios::app);
  ofsTotalByte << Simulator::Now().GetNanoSeconds();
  for(std::map<uint16_t, uint64_t>::const_iterator it = totalByte.begin(); it != totalByte.end(); ++it)
  {
    ofsTotalByte << "\t" << (*it).second;
  }
  ofsTotalByte << std::endl;
  
  sprintf(filename, "%sOnu%d%sTotalPacket.txt", m_outputFilename.c_str(), m_device->GetOnuId(), str.c_str());
  std::ofstream ofsTotalPacket(filename, std::ios::out | std::ios::app);
  ofsTotalPacket << Simulator::Now().GetNanoSeconds();
  for(std::map<uint16_t, uint64_t>::const_iterator it = totalPacket.begin(); it != totalPacket.end(); ++it)
  {
    ofsTotalPacket << "\t" << (*it).second;
  }
  ofsTotalPacket << std::endl;
}

void 
Ngpon2OnuTrafficMonitor::UpdateTotalValue ()
{
  m_dlRxTotalByteAll += m_dlRxByteAll;
  m_dlRxTotalPacketAll += m_dlRxPacketAll;
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_dlRxTotalByteChannel.begin(); it != m_dlRxTotalByteChannel.end(); ++it) m_dlRxTotalByteChannel[(*it).first] += m_dlRxByteChannel[(*it).first];
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_dlRxTotalPacketChannel.begin(); it != m_dlRxTotalPacketChannel.end(); ++it) m_dlRxTotalPacketChannel[(*it).first] += m_dlRxPacketChannel[(*it).first];
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlRxTotalByteXgem.begin(); it != m_dlRxTotalByteXgem.end(); ++it) m_dlRxTotalByteXgem[(*it).first] += m_dlRxByteXgem[(*it).first];
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlRxTotalPacketXgem.begin(); it != m_dlRxTotalPacketXgem.end(); ++it) m_dlRxTotalPacketXgem[(*it).first] += m_dlRxPacketXgem[(*it).first];
  
  m_ulRxTotalByteAll += m_ulRxByteAll;
  m_ulRxTotalPacketAll += m_ulRxPacketAll;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_ulRxTotalByteTcont.begin(); it != m_ulRxTotalByteTcont.end(); ++it) m_ulRxTotalByteTcont[(*it).first] += m_ulRxByteTcont[(*it).first];
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_ulRxTotalPacketTcont.begin(); it != m_ulRxTotalPacketTcont.end(); ++it) m_ulRxTotalPacketTcont[(*it).first] += m_ulRxPacketTcont[(*it).first];
  
  m_ulTxTotalByteAll += m_ulTxByteAll;
  m_ulTxTotalPacketAll += m_ulTxPacketAll;
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_ulTxTotalByteChannel.begin(); it != m_ulTxTotalByteChannel.end(); ++it) m_ulTxTotalByteChannel[(*it).first] += m_ulTxByteChannel[(*it).first];
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_ulTxTotalPacketChannel.begin(); it != m_ulTxTotalPacketChannel.end(); ++it) m_ulTxTotalPacketChannel[(*it).first] += m_ulTxPacketChannel[(*it).first];
}

void 
Ngpon2OnuTrafficMonitor::UpdateCycleValue ()
{
  m_dlRxByteAll = 0;
  m_dlRxPacketAll = 0;
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_dlRxByteChannel.begin(); it != m_dlRxByteChannel.end(); ++it) m_dlRxByteChannel[(*it).first] = 0;
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_dlRxPacketChannel.begin(); it != m_dlRxPacketChannel.end(); ++it) m_dlRxPacketChannel[(*it).first] = 0;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlRxByteXgem.begin(); it != m_dlRxByteXgem.end(); ++it) m_dlRxByteXgem[(*it).first] = 0;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_dlRxPacketXgem.begin(); it != m_dlRxPacketXgem.end(); ++it) m_dlRxPacketXgem[(*it).first] = 0;
  
  m_ulRxByteAll = 0;
  m_ulRxPacketAll = 0;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_ulRxByteTcont.begin(); it != m_ulRxByteTcont.end(); ++it) m_ulRxByteTcont[(*it).first] = 0;
  for(std::map<uint16_t, uint64_t>::const_iterator it = m_ulRxPacketTcont.begin(); it != m_ulRxPacketTcont.end(); ++it) m_ulRxPacketTcont[(*it).first] = 0;
  
  m_ulTxByteAll = 0;
  m_ulTxPacketAll = 0;
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_ulTxByteChannel.begin(); it != m_ulTxByteChannel.end(); ++it) m_ulTxByteChannel[(*it).first] = 0;
  for(std::map<uint8_t, uint64_t>::const_iterator it = m_ulTxPacketChannel.begin(); it != m_ulTxPacketChannel.end(); ++it) m_ulTxPacketChannel[(*it).first] = 0;
}

void 
Ngpon2OnuTrafficMonitor::InitializeStatsFile ()
{
  // DL Rx
  InitializeStatsFileValue ("DlRxAll");
  InitializeStatsFileMap ("DlRxChannelByte", m_dlRxByteChannel);
  InitializeStatsFileMap ("DlRxChannelPacket", m_dlRxPacketChannel);
  InitializeStatsFileMap ("DlRxChannelBps", m_dlRxByteChannel);
  InitializeStatsFileMap ("DlRxChannelPps", m_dlRxPacketChannel);
  InitializeStatsFileMap ("DlRxChannelTotalByte", m_dlRxTotalByteChannel);
  InitializeStatsFileMap ("DlRxChannelTotalPacket", m_dlRxTotalPacketChannel);
  InitializeStatsFileMap ("DlRxXgemByte", m_dlRxByteXgem);
  InitializeStatsFileMap ("DlRxXgemPacket", m_dlRxPacketXgem);
  InitializeStatsFileMap ("DlRxXgemBps", m_dlRxByteXgem);
  InitializeStatsFileMap ("DlRxXgemPps", m_dlRxPacketXgem);
  InitializeStatsFileMap ("DlRxXgemTotalByte", m_dlRxTotalByteXgem);
  InitializeStatsFileMap ("DlRxXgemTotalPacket", m_dlRxTotalPacketXgem);
  
  // UL Rx
  InitializeStatsFileValue ("UlRxAll");
  InitializeStatsFileMap ("UlRxTcontByte", m_ulRxByteTcont);
  InitializeStatsFileMap ("UlRxTcontPacket", m_ulRxPacketTcont);
  InitializeStatsFileMap ("UlRxTcontBps", m_ulRxByteTcont);
  InitializeStatsFileMap ("UlRxTcontPps", m_ulRxPacketTcont);
  InitializeStatsFileMap ("UlRxTcontTotalByte", m_ulRxTotalByteTcont);
  InitializeStatsFileMap ("UlRxTcontTotalPacket", m_ulRxTotalPacketTcont);
  
  // UL Tx
  InitializeStatsFileValue ("UlTxAll");
  InitializeStatsFileMap ("UlTxChannelByte", m_ulTxByteChannel);
  InitializeStatsFileMap ("UlTxChannelPacket", m_ulTxPacketChannel);
  InitializeStatsFileMap ("UlTxChannelBps", m_ulTxByteChannel);
  InitializeStatsFileMap ("UlTxChannelPps", m_ulTxPacketChannel);
  InitializeStatsFileMap ("UlTxChannelTotalByte", m_ulTxTotalByteChannel);
  InitializeStatsFileMap ("UlTxChannelTotalPacket", m_ulTxTotalPacketChannel);
  
}

void 
Ngpon2OnuTrafficMonitor::InitializeStatsFileValue (std::string outputFilename)
{
  char filename[256];
  sprintf(filename, "%sOnu%d%s.txt", m_outputFilename.c_str(), m_device->GetOnuId(), outputFilename.c_str());
  std::ofstream ofs;
  ofs.open(filename);
  ofs << "time[ns]\tbytes\tpackets\tbps\tpps\ttotalBytes\ttotalPackets" << std::endl;
  ofs.close();
}

void 
Ngpon2OnuTrafficMonitor::InitializeStatsFileMap (std::string outputFilename, std::map<uint8_t, uint64_t> map)
{
  char filename[256];
  sprintf(filename, "%sOnu%d%s.txt", m_outputFilename.c_str(), m_device->GetOnuId(), outputFilename.c_str());
  std::ofstream ofs;
  ofs.open(filename);
  ofs << "time[ns]";
  for(std::map<uint8_t, uint64_t>::const_iterator it = map.begin(); it != map.end(); ++it) ofs << "\t" << (uint16_t)(*it).first;
  ofs << std::endl;
  ofs.close();
}

void 
Ngpon2OnuTrafficMonitor::InitializeStatsFileMap (std::string outputFilename, std::map<uint16_t, uint64_t> map)
{
  char filename[256];
  sprintf(filename, "%sOnu%d%s.txt", m_outputFilename.c_str(), m_device->GetOnuId(), outputFilename.c_str());
  std::ofstream ofs;
  ofs.open(filename);
  ofs << "time[ns]";
  for(std::map<uint16_t, uint64_t>::const_iterator it = map.begin(); it != map.end(); ++it) ofs << "\t" << (*it).first;
  ofs << std::endl;
  ofs.close();
}

}//namespace ns3
