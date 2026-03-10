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

#ifndef NGPON2_NET_DEVICE_H
#define NGPON2_NET_DEVICE_H

#include "ns3/traced-callback.h"
#include "ns3/packet.h"

#include "pon-net-device.h"
#include "ngpon2-phy.h"




namespace ns3{

/**
 * \ingroup  pon
 * \defgroup ngpon2 NG-PON2 models
 *
 */

/////////////////////////////////////Ngpon2-Interface Statistics
class Ngpon2NetDeviceStatistics
{
  const static uint8_t DEFAULT_CHANNEL = 4;

public:
  uint64_t m_currentTime;  //current simulation time: nanosecond

  uint64_t m_rxFromUpperLayerPkts;
  uint64_t m_rxFromNgpon2Pkts;
  uint64_t m_rxFromChannelPkts[DEFAULT_CHANNEL];

  uint64_t m_passToUpperLayerPkts;
  uint64_t m_passToNgpon2Pkts;
  uint64_t m_passToChannelPkts[DEFAULT_CHANNEL];

  uint64_t m_overallQueueDropPkts;

  uint64_t m_rxFromUpperLayerBytes;
  uint64_t m_rxFromNgpon2Bytes;
  uint64_t m_rxFromChannelBytes[DEFAULT_CHANNEL];

  uint64_t m_passToUpperLayerBytes;
  uint64_t m_passToNgpon2Bytes;
  uint64_t m_passToChannelBytes[DEFAULT_CHANNEL];

  uint64_t m_overallQueueDropBytes;

  void initialize ();
};




/**
 * \ingroup ngpon2
 * \brief The NG-PON2 net device. It is the main class that interacts with upper layers and the optical distribution channel.
 *
 */

class Ngpon2NetDevice: public PonNetDevice
{
  const static uint16_t DEFAULT_NGPON2_MTU = 16383;          //Unit: byte; For Ngpon2 (14-bits payload length indicator).

public:
  const static uint64_t HISTORY_2_MAINTAIN = 1000000000;     //unit: nanosecond;   1 seconds

  /**
   * \brief Constructor
   */
  Ngpon2NetDevice ( );
  virtual ~Ngpon2NetDevice ( ) ;

  /**
   * \brief receive sdu from upper layers
   */
  //process one packet from upper layers to be transmitted in the future. 
  //Note that we cannot use the addresses in parameters since they are MAC-layer addresses.
  //Otherwise, we cannot assign multiple XGEM ports to one network interface.
  //The main function is to put the packet into the corresponding queue. return false if the queue is full.
  //They mainly implement packet traces. DoSend and DoSendFrom will do the real work.
  virtual bool Send (Ptr<Packet> packet, const Address& dest, uint16_t protocolNumber);
  virtual bool SendFrom (Ptr<Packet> packet, const Address& source, const Address& dest, uint16_t protocolNumber);




  /**
   * \brief pass sdu to the upper layer. It will be called by XgemEngine after one SDU is received (and reassembed).
   * \param sdu the data received from the peer through ngpon2 channel
   */
  void SendSduToUpperLayer (const Ptr<Packet>& sdu);

  /**
   * \brief trace the event that one packet will be trnsmitted on ngpon2
   *        called by Xgem engines when they get one packet from a connection for transmitting.
   */
  void TraceVirtualQueueDequeueEvent (const Ptr<Packet>& packet);

  /**
   * \brief trace the packet for supporting pcap capability.
   * called by Ngpon2NetDevice (sdu from upper layer) and Xgem engines (sdu from the peer).
   */
  void TraceForSniffers (const Ptr<Packet>& packet);

  /**
   * \brief get the cumulative statistics of one Ngpon2NetDevice
   */
  Ngpon2NetDeviceStatistics& GetStatistics ();

  /**
   * \brief Set physical layer parameters/routines that are common for both OLT and ONU. 
   */
  void SetNgpon2Phy (const Ptr<Ngpon2Phy>& phy);

  /**
   * \brief get physical layer parameters/routines that are common for both OLT and ONU. 
   */
  const Ptr<Ngpon2Phy>& GetNgpon2Phy ( ) const;

  //////////////////////////////////required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;




protected:
  Ngpon2NetDeviceStatistics m_stat;  //per netdevice statistics

  Ptr<Ngpon2Phy> m_commonPhy;    //physical layer parameters/routines that are common for both OLT and ONU.

  //Trace sources for the whole network device statistics
  TracedCallback<const Ngpon2NetDeviceStatistics& > m_deviceStatisticsTrace;

private:
  //process one packet from upper layers. Note that we cannot use the addresses in parameters since they are MAC-layer addresses.
  //Otherwise, we cannot assign multiple XGEM ports to one network interface.
  //The main function is to put the packet into the corresponding queue. return false if the queue is full.
  virtual bool DoSend (const Ptr<Packet>& packet, const Address& dest, uint16_t protocolNumber) = 0;    
  virtual bool DoSendFrom (const Ptr<Packet>& packet, const Address& source, const Address& dest, uint16_t protocolNumber) = 0;

  //Trace sources for simulating a virtual per-device queue: enqueue, dequeue, drop events
  TracedCallback< Ptr<const Packet> > m_traceEnqueueVirtual;
  TracedCallback< Ptr<const Packet> > m_traceDequeueVirtual;
  TracedCallback< Ptr<const Packet> > m_traceDropVirtual;

  //Trace source designed to simulate a packet sniffer facility (tcpdump).
  //Note that ONU does not reassemble packets for other ONUs. 
  //Thus, there is no difference between the following two trace sources.
  TracedCallback< Ptr<const Packet> > m_snifferTrace;
  TracedCallback< Ptr<const Packet> > m_promiscSnifferTrace;

};




///////////////////////////////INLINE functions
inline Ngpon2NetDeviceStatistics& 
Ngpon2NetDevice::GetStatistics ()
{
  return m_stat;
}

inline void 
Ngpon2NetDevice::SetNgpon2Phy (const Ptr<Ngpon2Phy>& phy)
{
  m_commonPhy = phy;
}
inline const Ptr<Ngpon2Phy>& 
Ngpon2NetDevice::GetNgpon2Phy ( ) const
{
  NS_ASSERT_MSG ((m_commonPhy !=0), "phy has not been set yet.");
  return m_commonPhy;
}




} //namespace ns3
#endif /* NGPON2_NET_DEVICE_H */
