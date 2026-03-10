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

#ifndef NGPON2_ONU_TRAFFIC_MONITOR_H
#define NGPON2_ONU_TRAFFIC_MONITOR_H

#include "ns3/object.h"

#include "ngpon2-ds-frame.h"
#include "ngpon2-onu-engine.h"
#include "ngpon2-tcont-onu.h"
#include "ngpon2-channel.h"




namespace ns3{

/**
 * \ingroup ngpon2
 * \brief The class used to monitor traffic of NG-PON2 at ONU side. 
 *
 */

class Ngpon2OnuTrafficMonitor : public Ngpon2OnuEngine
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OnuTrafficMonitor ();
  virtual ~Ngpon2OnuTrafficMonitor ();

  bool GetMonitorFlag ();
  void SetOutputFilename (std::string outputFilename);
  void StartMonitor ();
  void AddChannelForMonitor (uint8_t numChannel);
  void AddDsConnectionForMonitor (uint16_t xgemPort);
  void AddUsConnectionForMonitor (uint16_t allocId);

  void MonitorDlRxSdu (uint8_t channelId, uint16_t xgemPort, uint32_t size);
  void MonitorUlRx (uint16_t allocId, uint32_t size);
  void MonitorUlTx (uint8_t channelId, uint32_t size);

  void GetStatsPeriodically ();
  void OutputStats (std::string str, const uint64_t& byte, const uint64_t& packet, const uint64_t& totalByte, const uint64_t& totalPacket);
  void OutputStats (std::string str, const std::map<uint8_t, uint64_t>& byte, const std::map<uint8_t, uint64_t>& packet, const std::map<uint8_t, uint64_t>& totalByte, const std::map<uint8_t, uint64_t>& totalPacket);
  void OutputStats (std::string str, const std::map<uint16_t, uint64_t>& byte, const std::map<uint16_t, uint64_t>& packet, const std::map<uint16_t, uint64_t>& totalByte, const std::map<uint16_t, uint64_t>& totalPacket);
  void UpdateTotalValue ();
  void UpdateCycleValue ();
  void InitializeStatsFile ();
  void InitializeStatsFileValue (std::string outputFilename);
  void InitializeStatsFileMap (std::string outputFilename, std::map<uint8_t, uint64_t> map);
  void InitializeStatsFileMap (std::string outputFilename, std::map<uint16_t, uint64_t> map);


  //////////////////////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;

protected:




private:




protected:




private:
  bool m_monitorFlag;
  std::string m_outputFilename;
  uint32_t m_monitorInterval;

  // DL Rx
  uint64_t m_dlRxByteAll;
  uint64_t m_dlRxPacketAll;
  std::map<uint8_t, uint64_t> m_dlRxByteChannel;
  std::map<uint8_t, uint64_t> m_dlRxPacketChannel;
  std::map<uint16_t, uint64_t> m_dlRxByteXgem;
  std::map<uint16_t, uint64_t> m_dlRxPacketXgem;
 
  uint64_t m_dlRxTotalByteAll;
  uint64_t m_dlRxTotalPacketAll;
  std::map<uint8_t, uint64_t> m_dlRxTotalByteChannel;
  std::map<uint8_t, uint64_t> m_dlRxTotalPacketChannel;
  std::map<uint16_t, uint64_t> m_dlRxTotalByteXgem;
  std::map<uint16_t, uint64_t> m_dlRxTotalPacketXgem;

  // UL Rx
  uint64_t m_ulRxByteAll;
  uint64_t m_ulRxPacketAll;
  std::map<uint16_t, uint64_t> m_ulRxByteTcont;
  std::map<uint16_t, uint64_t> m_ulRxPacketTcont;

  uint64_t m_ulRxTotalByteAll;
  uint64_t m_ulRxTotalPacketAll;
  std::map<uint16_t, uint64_t> m_ulRxTotalByteTcont;
  std::map<uint16_t, uint64_t> m_ulRxTotalPacketTcont;

  // UL Tx (usBurst)
  uint64_t m_ulTxByteAll;
  uint64_t m_ulTxPacketAll;
  std::map<uint8_t, uint64_t> m_ulTxByteChannel;
  std::map<uint8_t, uint64_t> m_ulTxPacketChannel;
 
  uint64_t m_ulTxTotalByteAll;
  uint64_t m_ulTxTotalPacketAll;
  std::map<uint8_t, uint64_t> m_ulTxTotalByteChannel;
  std::map<uint8_t, uint64_t> m_ulTxTotalPacketChannel;

};

///////////////////////////////////////////////////INLINE FUNCTIONS




}; // namespace ns3
#endif /* NGPON2_ONU_TRAFFIC_MONITOR_H */
