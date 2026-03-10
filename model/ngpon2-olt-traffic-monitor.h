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

#ifndef NGPON2_OLT_TRAFFIC_MONITOR_H
#define NGPON2_OLT_TRAFFIC_MONITOR_H

#include "ns3/object.h"

#include "ngpon2-ds-frame.h"
#include "ngpon2-olt-engine.h"
#include "ngpon2-tcont-olt.h"
#include "ngpon2-channel.h"




namespace ns3{

/**
 * \ingroup ngpon2
 * \brief The class used to monitor traffic of NG-PON2 at OLT side. 
 *
 */

class Ngpon2OltTrafficMonitor : public Ngpon2OltEngine
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OltTrafficMonitor ();
  virtual ~Ngpon2OltTrafficMonitor ();

  bool GetMonitorFlag ();
  void SetOutputFilename (std::string outputFilename);
  void StartMonitor ();
  void AddChannelForMonitor (uint8_t numChannel);
  void AddDsConnectionForMonitor (uint16_t xgemPort, uint16_t onuId);
  void AddUsConnectionForMonitor (uint16_t allocId, uint16_t onuId);

  void MonitorDlRx (uint16_t xgemPort, uint16_t onuId, uint32_t size);
  void MonitorDlTxChannel (uint8_t channelId, uint32_t size);
  void MonitorDlTxXgem (uint16_t xgemPort, uint16_t onuId, uint32_t size);
  void MonitorUlRxBurst (uint8_t channelId, uint16_t onuId, uint32_t size);
  void MonitorUlRxSdu (uint8_t channelId, uint16_t allocId, uint16_t onuId, uint32_t size);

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

  uint64_t GetDlRxByteAll ();
  uint64_t GetDlRxPacketAll ();
  uint64_t GetDlRxByteXgem (uint16_t xgemId);
  uint64_t GetDlRxPacketXgem (uint16_t xgemId);
  uint64_t GetDlRxByteOnu (uint16_t onuId);
  uint64_t GetDlRxPacketOnu (uint16_t onuId);

  uint64_t GetDlRxTotalByteAll ();
  uint64_t GetDlRxTotalPacketAll ();
  uint64_t GetDlRxTotalByteXgem (uint16_t xgemId);
  uint64_t GetDlRxTotalPacketXgem (uint16_t xgemId);
  uint64_t GetDlRxTotalByteOnu (uint16_t onuId);
  uint64_t GetDlRxTotalPacketOnu (uint16_t onuId);

  uint64_t GetDlTxByteAll ();
  uint64_t GetDlTxPacketAll ();
  uint64_t GetDlTxByteChannel (uint8_t chId);
  uint64_t GetDlTxPacketChannel (uint8_t chId);
  uint64_t GetDlTxByteXgem (uint16_t xgemId);
  uint64_t GetDlTxPacketXgem (uint16_t xgemId);
  uint64_t GetDlTxByteOnu (uint16_t onuId);
  uint64_t GetDlTxPacketOnu (uint16_t onuId);

  uint64_t GetDlTxTotalByteAll ();
  uint64_t GetDlTxTotalPacketAll ();
  uint64_t GetDlTxTotalByteChannel (uint8_t chId);
  uint64_t GetDlTxTotalPacketChannel (uint8_t chId);
  uint64_t GetDlTxTotalByteXgem (uint16_t xgemId);
  uint64_t GetDlTxTotalPacketXgem (uint16_t xgemId);
  uint64_t GetDlTxTotalByteOnu (uint16_t onuId);
  uint64_t GetDlTxTotalPacketOnu (uint16_t onuId);

  uint64_t GetUlRxBurstByteAll ();
  uint64_t GetUlRxBurstPacketAll ();
  uint64_t GetUlRxBurstByteChannel (uint8_t chId);
  uint64_t GetUlRxBurstPacketChannel (uint8_t chId);
  uint64_t GetUlRxBurstByteOnu (uint16_t onuId);
  uint64_t GetUlRxBurstPacketOnu (uint16_t onuId);
  
  uint64_t GetUlRxBurstTotalByteAll ();
  uint64_t GetUlRxBurstTotalPacketAll ();
  uint64_t GetUlRxBurstTotalByteChannel (uint8_t chId);
  uint64_t GetUlRxBurstTotalPacketChannel (uint8_t chId);
  uint64_t GetUlRxBurstTotalByteOnu (uint16_t onuId);
  uint64_t GetUlRxBurstTotalPacketOnu (uint16_t onuId);
  
  uint64_t GetUlRxSduByteAll ();
  uint64_t GetUlRxSduPacketAll ();
  uint64_t GetUlRxSduByteChannel (uint8_t chId);
  uint64_t GetUlRxSduPacketChannel (uint8_t chId);
  uint64_t GetUlRxSduByteTcont (uint16_t allocId);
  uint64_t GetUlRxSduPacketTcont (uint16_t allocId);
  uint64_t GetUlRxSduByteOnu (uint16_t onuId);
  uint64_t GetUlRxSduPacketOnu (uint16_t onuId);
  
  uint64_t GetUlRxSduTotalByteAll ();
  uint64_t GetUlRxSduTotalPacketAll ();
  uint64_t GetUlRxSduTotalByteChannel (uint8_t chId);
  uint64_t GetUlRxSduTotalPacketChannel (uint8_t chId);
  uint64_t GetUlRxSduTotalByteTcont (uint16_t allocId);
  uint64_t GetUlRxSduTotalPacketTcont (uint16_t allocId);
  uint64_t GetUlRxSduTotalByteOnu (uint16_t onuId);
  uint64_t GetUlRxSduTotalPacketOnu (uint16_t onuId);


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
  uint32_t m_monitorOffset;

  // DL Rx
  uint64_t m_dlRxByteAll;
  uint64_t m_dlRxPacketAll;
  std::map<uint16_t, uint64_t> m_dlRxByteXgem;
  std::map<uint16_t, uint64_t> m_dlRxPacketXgem;
  std::map<uint16_t, uint64_t> m_dlRxByteOnu;
  std::map<uint16_t, uint64_t> m_dlRxPacketOnu;

  uint64_t m_dlRxTotalByteAll;
  uint64_t m_dlRxTotalPacketAll;
  std::map<uint16_t, uint64_t> m_dlRxTotalByteXgem;
  std::map<uint16_t, uint64_t> m_dlRxTotalPacketXgem;
  std::map<uint16_t, uint64_t> m_dlRxTotalByteOnu;
  std::map<uint16_t, uint64_t> m_dlRxTotalPacketOnu;

  // DL Tx
  uint64_t m_dlTxByteAll;
  uint64_t m_dlTxPacketAll;
  std::map<uint8_t, uint64_t> m_dlTxByteChannel;
  std::map<uint8_t, uint64_t> m_dlTxPacketChannel;
  std::map<uint16_t, uint64_t> m_dlTxByteXgem;
  std::map<uint16_t, uint64_t> m_dlTxPacketXgem;
  std::map<uint16_t, uint64_t> m_dlTxByteOnu;
  std::map<uint16_t, uint64_t> m_dlTxPacketOnu;

  uint64_t m_dlTxTotalByteAll;
  uint64_t m_dlTxTotalPacketAll;
  std::map<uint8_t, uint64_t> m_dlTxTotalByteChannel;
  std::map<uint8_t, uint64_t> m_dlTxTotalPacketChannel;
  std::map<uint16_t, uint64_t> m_dlTxTotalByteXgem;
  std::map<uint16_t, uint64_t> m_dlTxTotalPacketXgem;
  std::map<uint16_t, uint64_t> m_dlTxTotalByteOnu;
  std::map<uint16_t, uint64_t> m_dlTxTotalPacketOnu;

  // UL Rx (usBurst)
  uint64_t m_ulRxBurstByteAll;
  uint64_t m_ulRxBurstPacketAll;
  std::map<uint8_t, uint64_t> m_ulRxBurstByteChannel;
  std::map<uint8_t, uint64_t> m_ulRxBurstPacketChannel;
  std::map<uint16_t, uint64_t> m_ulRxBurstByteOnu;
  std::map<uint16_t, uint64_t> m_ulRxBurstPacketOnu;

  uint64_t m_ulRxBurstTotalByteAll;
  uint64_t m_ulRxBurstTotalPacketAll;
  std::map<uint8_t, uint64_t> m_ulRxBurstTotalByteChannel;
  std::map<uint8_t, uint64_t> m_ulRxBurstTotalPacketChannel;
  std::map<uint16_t, uint64_t> m_ulRxBurstTotalByteOnu;
  std::map<uint16_t, uint64_t> m_ulRxBurstTotalPacketOnu;

  // UL Rx (Sdu)
  uint64_t m_ulRxSduByteAll;
  uint64_t m_ulRxSduPacketAll;
  std::map<uint8_t, uint64_t> m_ulRxSduByteChannel;
  std::map<uint8_t, uint64_t> m_ulRxSduPacketChannel;
  std::map<uint16_t, uint64_t> m_ulRxSduByteTcont;
  std::map<uint16_t, uint64_t> m_ulRxSduPacketTcont;
  std::map<uint16_t, uint64_t> m_ulRxSduByteOnu;
  std::map<uint16_t, uint64_t> m_ulRxSduPacketOnu;

  uint64_t m_ulRxSduTotalByteAll;
  uint64_t m_ulRxSduTotalPacketAll;
  std::map<uint8_t, uint64_t> m_ulRxSduTotalByteChannel;
  std::map<uint8_t, uint64_t> m_ulRxSduTotalPacketChannel;
  std::map<uint16_t, uint64_t> m_ulRxSduTotalByteTcont;
  std::map<uint16_t, uint64_t> m_ulRxSduTotalPacketTcont;
  std::map<uint16_t, uint64_t> m_ulRxSduTotalByteOnu;
  std::map<uint16_t, uint64_t> m_ulRxSduTotalPacketOnu;

};

///////////////////////////////////////////////////INLINE FUNCTIONS

inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlRxByteAll ()
{
  return m_dlRxByteAll;
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlRxPacketAll ()
{
  return m_dlRxPacketAll;
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlRxByteXgem (uint16_t xgemId)
{
  return m_dlRxByteXgem[xgemId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlRxPacketXgem (uint16_t xgemId)
{
  return m_dlRxPacketXgem[xgemId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlRxByteOnu (uint16_t onuId)
{
  return m_dlRxByteOnu[onuId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlRxPacketOnu (uint16_t onuId)
{
  return m_dlRxPacketOnu[onuId];
}

inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlRxTotalByteAll ()
{
  return m_dlRxTotalByteAll;
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlRxTotalPacketAll ()
{
  return m_dlRxTotalPacketAll;
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlRxTotalByteXgem (uint16_t xgemId)
{
  return m_dlRxTotalByteXgem[xgemId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlRxTotalPacketXgem (uint16_t xgemId)
{
  return m_dlRxTotalPacketXgem[xgemId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlRxTotalByteOnu (uint16_t onuId)
{
  return m_dlRxTotalByteOnu[onuId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlRxTotalPacketOnu (uint16_t onuId)
{
  return m_dlRxTotalPacketOnu[onuId];
}

inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlTxByteAll ()
{
  return m_dlTxByteAll;
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlTxPacketAll (){
  return m_dlTxPacketAll;
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlTxByteChannel (uint8_t chId)
{
  return m_dlTxByteChannel[chId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlTxPacketChannel (uint8_t chId)
{
  return m_dlTxPacketChannel[chId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlTxByteXgem (uint16_t xgemId)
{
  return m_dlTxByteXgem[xgemId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlTxPacketXgem (uint16_t xgemId)
{
  return m_dlTxPacketXgem[xgemId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlTxByteOnu (uint16_t onuId)
{
  return m_dlTxByteOnu[onuId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlTxPacketOnu (uint16_t onuId)
{
  return m_dlTxPacketOnu[onuId];
}

inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlTxTotalByteAll ()
{
  return m_dlTxTotalByteAll;
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlTxTotalPacketAll ()
{
  return m_dlTxTotalPacketAll;
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlTxTotalByteChannel (uint8_t chId)
{
  return m_dlTxTotalByteChannel[chId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlTxTotalPacketChannel (uint8_t chId)
{
  return m_dlTxTotalPacketChannel[chId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlTxTotalByteXgem (uint16_t xgemId)
{
  return m_dlTxTotalByteXgem[xgemId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlTxTotalPacketXgem (uint16_t xgemId)
{
  return m_dlTxTotalPacketXgem[xgemId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlTxTotalByteOnu (uint16_t onuId)
{
  return m_dlTxTotalByteOnu[onuId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetDlTxTotalPacketOnu (uint16_t onuId){
  return m_dlTxTotalPacketOnu[onuId];
}

inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxBurstByteAll ()
{
  return m_ulRxBurstByteAll;
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxBurstPacketAll ()
{
  return m_ulRxBurstPacketAll;
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxBurstByteChannel (uint8_t chId)
{
  return m_ulRxBurstByteChannel[chId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxBurstPacketChannel (uint8_t chId)
{
  return m_ulRxBurstPacketChannel[chId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxBurstByteOnu (uint16_t onuId)
{
  return m_ulRxBurstByteOnu[onuId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxBurstPacketOnu (uint16_t onuId)
{
  return m_ulRxBurstPacketOnu[onuId];
}

inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxBurstTotalByteAll ()
{
  return m_ulRxBurstTotalByteAll;
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxBurstTotalPacketAll ()
{
  return m_ulRxBurstTotalPacketAll;
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxBurstTotalByteChannel (uint8_t chId)
{
  return m_ulRxBurstTotalByteChannel[chId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxBurstTotalPacketChannel (uint8_t chId)
{
  return m_ulRxBurstTotalPacketChannel[chId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxBurstTotalByteOnu (uint16_t onuId)
{
  return m_ulRxBurstTotalByteOnu[onuId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxBurstTotalPacketOnu (uint16_t onuId)
{
  return m_ulRxBurstTotalPacketOnu[onuId];
}

inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxSduByteAll ()
{
  return m_ulRxSduByteAll;
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxSduPacketAll ()
{
  return m_ulRxSduPacketAll;
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxSduByteChannel (uint8_t chId)
{
  return m_ulRxSduByteChannel[chId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxSduPacketChannel (uint8_t chId)
{
  return m_ulRxSduPacketChannel[chId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxSduByteTcont (uint16_t allocId)
{
  return m_ulRxSduByteTcont[allocId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxSduPacketTcont (uint16_t allocId)
{
  return m_ulRxSduPacketTcont[allocId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxSduByteOnu (uint16_t onuId)
{
  return m_ulRxSduByteOnu[onuId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxSduPacketOnu (uint16_t onuId)
{
  return m_ulRxSduPacketOnu[onuId];
}

inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxSduTotalByteAll ()
{
  return m_ulRxSduTotalByteAll;
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxSduTotalPacketAll ()
{
  return m_ulRxSduTotalPacketAll;
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxSduTotalByteChannel (uint8_t chId)
{
  return m_ulRxSduTotalByteChannel[chId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxSduTotalPacketChannel (uint8_t chId)
{
  return m_ulRxSduTotalPacketChannel[chId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxSduTotalByteTcont (uint16_t allocId)
{
  return m_ulRxSduTotalByteTcont[allocId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxSduTotalPacketTcont (uint16_t allocId)
{
  return m_ulRxSduTotalPacketTcont[allocId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxSduTotalByteOnu (uint16_t onuId)
{
  return m_ulRxSduTotalByteOnu[onuId];
}
inline uint64_t 
Ngpon2OltTrafficMonitor::GetUlRxSduTotalPacketOnu (uint16_t onuId)
{
  return m_ulRxSduTotalPacketOnu[onuId];
}


}; // namespace ns3
#endif /* NGPON2_OLT_TRAFFIC_MONITOR_H */
