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

#include "ngpon2-onu-dba-monitor.h"
#include "ngpon2-onu-net-device.h"
#include "ngpon2-channel.h"

#include <fstream>
#include <iostream>




NS_LOG_COMPONENT_DEFINE ("Ngpon2OnuDbaMonitor");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OnuDbaMonitor);

TypeId 
Ngpon2OnuDbaMonitor::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OnuDbaMonitor")
    .SetParent<Ngpon2OnuEngine> ()
    .AddConstructor<Ngpon2OnuDbaMonitor> ()
    .AddAttribute ("OutputFilename",
                   "Name of the file where the results will be saved.",
                   StringValue (""),
                   MakeStringAccessor (&Ngpon2OnuDbaMonitor::SetOutputFilename),
                   MakeStringChecker ())
  ;
  return tid;
}
TypeId
Ngpon2OnuDbaMonitor::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OnuDbaMonitor::Ngpon2OnuDbaMonitor ()
{
}
Ngpon2OnuDbaMonitor::~Ngpon2OnuDbaMonitor ()
{
}

void 
Ngpon2OnuDbaMonitor::SetOutputFilename (std::string outputFilename)
{
  m_outputFilename = outputFilename;
}

void 
Ngpon2OnuDbaMonitor::InitializeFile ()
{
  char filename[256];
  std::ofstream ofs;
  
  sprintf(filename, "%sDbaOnu%dBwallocation.txt", m_outputFilename.c_str(), m_device->GetOnuId());
  ofs.open(filename);
  ofs << "allocId\tdbruFlag\tPloamFlag\tstartTime\tgrantSize\tfwi\tburstProfileIndex\tcreateTime\treceiveTime"<< std::endl;
  ofs.close();
}

void 
Ngpon2OnuDbaMonitor::MonitorBwAllocation (const Ptr<Ngpon2FsBwAllocation>& bwAlloc)
{
  uint16_t allocId = bwAlloc->GetAllocId();
  uint8_t dbruFlag = bwAlloc->GetDbruFlag();
  uint8_t ploamFlag = bwAlloc->GetPloamuFlag();
  uint16_t startTime = bwAlloc->GetStartTime();
  uint16_t grantSize = bwAlloc->GetGrantSize();
  uint8_t fwi = bwAlloc->GetFwi();
  uint8_t burstProfileIndex = bwAlloc->GetBurstProfileIndex();
  uint64_t createTime = bwAlloc->GetCreateTime();
  uint64_t receiveTime = bwAlloc->GetReceiveTime();
  
  char filename[256];
  sprintf(filename, "%sDbaOnu%dBwallocation.txt", m_outputFilename.c_str(), m_device->GetOnuId());
  std::ofstream ofs(filename, std::ios::out | std::ios::app);
  ofs << allocId << "\t" << unsigned(dbruFlag) << "\t" << unsigned(ploamFlag) << "\t" << startTime << "\t" << grantSize << "\t" << unsigned(fwi) << "\t" << unsigned(burstProfileIndex) << "\t" << createTime << "\t" << receiveTime << std::endl;
}




}//namespace ns3
