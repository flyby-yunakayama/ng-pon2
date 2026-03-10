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

#include "ngpon2-olt-dba-monitor.h"
#include "ngpon2-olt-net-device.h"
#include "ngpon2-channel.h"

#include <fstream>
#include <iostream>




NS_LOG_COMPONENT_DEFINE ("Ngpon2OltDbaMonitor");

namespace ns3{

NS_OBJECT_ENSURE_REGISTERED (Ngpon2OltDbaMonitor);

TypeId 
Ngpon2OltDbaMonitor::GetTypeId (void)
{
  static TypeId tid = TypeId ("ns3::Ngpon2OltDbaMonitor")
    .SetParent<Ngpon2OltEngine> ()
    .AddConstructor<Ngpon2OltDbaMonitor> ()
    .AddAttribute ("OutputFilename",
                   "Name of the file where the results will be saved.",
                   StringValue (""),
                   MakeStringAccessor (&Ngpon2OltDbaMonitor::SetOutputFilename),
                   MakeStringChecker ())
  ;
  return tid;
}
TypeId
Ngpon2OltDbaMonitor::GetInstanceTypeId (void) const
{
  return GetTypeId ();
}

Ngpon2OltDbaMonitor::Ngpon2OltDbaMonitor ()
{
}
Ngpon2OltDbaMonitor::~Ngpon2OltDbaMonitor ()
{
}

void 
Ngpon2OltDbaMonitor::SetOutputFilename (std::string outputFilename)
{
  m_outputFilename = outputFilename;
}

void 
Ngpon2OltDbaMonitor::InitializeFile (uint8_t numChannel)
{
  char filename[256];
  std::ofstream ofs;
  
  sprintf(filename, "%sDbaOltBwmap.txt", m_outputFilename.c_str());
  ofs.open(filename);
  ofs << "time[ns]\tChannel\tnumBwAlloc"<< std::endl;
  ofs.close();
  
  sprintf(filename, "%sDbaOltDbruForBwMapGen.txt", m_outputFilename.c_str());
  ofs.open(filename);
  ofs << "time[ns]\tallocId\tonuId\tbufOcc\tcreateTime\treceiveTime"<< std::endl;
  ofs.close();

  for(uint16_t chId = 0; chId < numChannel; chId++)
  {
    sprintf(filename, "%sDbaOltAllocationCh%d.txt", m_outputFilename.c_str(), chId);
    ofs.open(filename);
    ofs << "time[ns]\tallocId\tsize2Assign\tallocatedSize" << std::endl;
    //ofs << "time[ns]\tallocId\ttcontIndex\ttotalSize2Assign\tsize2Assign\tallocatedSize\tleftDbaCycle2Poll" << std::endl;
    //ofs << "time[ns]\tallocId\textraInLastBwmap\tsize2Assign\tallocatedSize\tnumScheduledTconts\tleftSizeInThisBwmap" << std::endl;
    ofs.close();
    
    sprintf(filename, "%sDbaOltBwallocCh%d.txt", m_outputFilename.c_str(), chId);
    ofs.open(filename);
    ofs << "allocId\tdbruFlag\tPloamFlag\tstartTime\tgrantSize\tfwi\tburstProfileIndex\tcreateTime\treceiveTime"<< std::endl;
    ofs.close();
    
    sprintf(filename, "%sDbaOltStatusReportCh%d.txt", m_outputFilename.c_str(), chId);
    ofs.open(filename);
    ofs << "onuId\tallocId\tbufOcc\tcreateTime\treceiveTime" << std::endl;
    ofs.close();
  }
}

void 
Ngpon2OltDbaMonitor::MonitorBwMap (const Ptr<Ngpon2DsFrame>& dsFrame)
{
  uint8_t chId = dsFrame->GetChannelId();
  Ngpon2FsDsFrame& fsDsFrame = dsFrame->GetFsDsFrame();
  
  Ngpon2FsDsHeader& header = fsDsFrame.GetHeader();
  const Ptr<Ngpon2FsBwmap>& map = header.GetBwmap();

  uint64_t mapCreationTime = map->GetCreationTime();
  uint16_t numBwAlloc = map->GetNumberOfBwAllocation();
  
  char filename[256];
  sprintf(filename, "%sDbaOltBwmap.txt", m_outputFilename.c_str());
  std::ofstream ofs(filename, std::ios::out | std::ios::app);
  ofs << mapCreationTime << "\t" << unsigned(chId) << "\t" << numBwAlloc << std::endl;
  
  for(uint16_t bwAllocIndex = 0; bwAllocIndex < numBwAlloc; bwAllocIndex++)
  {
    const Ptr<Ngpon2FsBwAllocation>& bwAlloc = map->GetBwAllocationByIndex (bwAllocIndex);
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
    sprintf(filename, "%sDbaOltBwallocCh%d.txt", m_outputFilename.c_str(), chId);
    std::ofstream ofsCh(filename, std::ios::out | std::ios::app);
    ofsCh << allocId << "\t" << unsigned(dbruFlag) << "\t" << unsigned(ploamFlag) << "\t" << startTime << "\t" << grantSize << "\t" << unsigned(fwi) << "\t" << unsigned(burstProfileIndex) << "\t" << createTime << "\t" << receiveTime << std::endl;
  }

}

void 
Ngpon2OltDbaMonitor::MonitorStatusReport (uint8_t channelId, const Ptr<Ngpon2FsDbru>& report, uint16_t onuId, uint16_t allocId)
{
  char filename[256];
  sprintf(filename, "%sDbaOltStatusReportCh%d.txt", m_outputFilename.c_str(), channelId);
  std::ofstream ofs(filename, std::ios::out | std::ios::app);
  ofs << onuId << "\t" << allocId << "\t" << report->GetBufOcc() << "\t" << report->GetCreateTime() << "\t" << report->GetReceiveTime() << std::endl;
}

void 
Ngpon2OltDbaMonitor::MonitorDbruForBwMapGeneration (uint16_t allocId, uint16_t onuId, const Ptr<Ngpon2FsDbru>& dbru)
{
  if(dbru != 0)
  {
    if(dbru->GetBufOcc () > 0)
    {
      char filename[256];
      sprintf(filename, "%sDbaOltDbruForBwMapGen.txt", m_outputFilename.c_str());
      std::ofstream ofs(filename, std::ios::out | std::ios::app);
      
      ofs << Simulator::Now().GetNanoSeconds() << "\t";
      ofs << allocId << "\t";
      ofs << onuId << "\t";
      ofs << dbru->GetBufOcc () << "\t";
      ofs << dbru->GetCreateTime () << "\t";
      ofs << dbru->GetReceiveTime () << std::endl;
    }
  }
}

void Ngpon2OltDbaMonitor::MonitorAllocation (uint8_t channelId, uint16_t allocId, uint32_t size2Assign, uint16_t allocatedSize)
{
  char filename[256];
  sprintf(filename, "%sDbaOltAllocationCh%d.txt", m_outputFilename.c_str(), channelId);
  std::ofstream ofs(filename, std::ios::out | std::ios::app);
  ofs << Simulator::Now().GetNanoSeconds() << "\t";
  ofs << allocId << "\t";
  ofs << size2Assign << "\t";
  ofs << allocatedSize << std::endl;
}




}//namespace ns3
