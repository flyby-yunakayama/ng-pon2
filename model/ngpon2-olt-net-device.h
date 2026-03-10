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

#ifndef NGPON2_OLT_NET_DEVICE_H
#define NGPON2_OLT_NET_DEVICE_H

#include <vector>

#include "ns3/address.h"
#include "ns3/packet.h"
#include "ns3/simulator.h"

#include "ngpon2-net-device.h"
#include "ngpon2-olt-conn-manager.h"
#include "ngpon2-olt-ploam-engine.h"
#include "ngpon2-olt-omci-engine.h"

#include "ngpon2-olt-xgem-engine.h"
#include "ngpon2-olt-ds-scheduler.h"
#include "ngpon2-olt-dba-engine.h"
#include "ngpon2-olt-framing-engine.h"
#include "ngpon2-olt-phy-adapter.h"
#include "ngpon2-olt-dwa-engine.h"
#include "ngpon2-olt-dba-monitor.h"
#include "ngpon2-olt-dwa-monitor.h"
#include "ngpon2-olt-traffic-monitor.h"

#include "ngpon2-channel.h"




namespace ns3{

/**
 * \ingroup ngpon2
 * \brief The NG-PON2 net device at OLT-side. It is the main class for OLT that interacts with upper layers and the optical distribution channel.
 *
 */

class Ngpon2OltNetDevice: public Ngpon2NetDevice
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OltNetDevice ( );
  virtual ~Ngpon2OltNetDevice ( );

  /**
   * \brief receive one upstream burst from ngpon2 channel. Inherited from PonNetDevice
   */
  virtual void ReceivePonFrameFromChannel (const Ptr<PonFrame>& frame);




  ///////////////////////////////////////////////////////member variable accessors
  const Ptr<Ngpon2OltConnManager>& GetConnManager ( ) const;
  void SetConnManager (const Ptr<Ngpon2OltConnManager>& oltConnManager);

  const Ptr<Ngpon2OltDsScheduler>& GetDsScheduler (uint8_t channelId) const;
  void SetDsScheduler (const Ptr<Ngpon2OltDsScheduler>& oltDsScheduler);

  const Ptr<Ngpon2OltDbaEngine>& GetDbaEngine (uint8_t channelId) const;
  void SetDbaEngine (const Ptr<Ngpon2OltDbaEngine>& oltDbaEngine);

  const Ptr<Ngpon2OltPloamEngine>& GetPloamEngine (uint8_t channelId) const;
  void SetPloamEngine (const Ptr<Ngpon2OltPloamEngine>& oltPloamEngine);

  const Ptr<Ngpon2OltFramingEngine>& GetFramingEngine (uint8_t channelId) const;
  void SetFramingEngine (const Ptr<Ngpon2OltFramingEngine>& oltFramingEngine);

  void SetPhyAdapter (const Ptr<Ngpon2OltPhyAdapter>& phy);
  const Ptr<Ngpon2OltPhyAdapter>& GetPhyAdapter (uint8_t channelId) const;

  void SetXgemEngine (const Ptr<Ngpon2OltXgemEngine>& engine);
  const Ptr<Ngpon2OltXgemEngine>& GetXgemEngine (uint8_t channelId) const;

  void SetOmciEngine (const Ptr<Ngpon2OltOmciEngine>& engine);
  const Ptr<Ngpon2OltOmciEngine>& GetOmciEngine (uint8_t channelId) const;

  const Ptr<Ngpon2OltDwaEngine>& GetDwaEngine ( ) const;
  void SetDwaEngine (const Ptr<Ngpon2OltDwaEngine>& oltDwaEngine);

  const Ptr<Ngpon2OltDbaMonitor>& GetDbaMonitor ( ) const;
  void SetDbaMonitor (const Ptr<Ngpon2OltDbaMonitor>& oltDbaMonitor);

  const Ptr<Ngpon2OltDwaMonitor>& GetDwaMonitor ( ) const;
  void SetDwaMonitor (const Ptr<Ngpon2OltDwaMonitor>& oltDwaMonitor);

  const Ptr<Ngpon2OltTrafficMonitor>& GetTrafficMonitor ( ) const;
  void SetTrafficMonitor (const Ptr<Ngpon2OltTrafficMonitor>& oltTrafficMonitor);

  const Ptr<Ngpon2Channel>& GetChannel (uint8_t channelId) const;
  void SetWdmChannel (const Ptr<Ngpon2Channel>& ngpon2Channel);
  Ptr<Channel> GetChannel ( ) const;




  //////////////////////////////////////////////////////////required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;




protected:
  //virtual void DoStart (void);
  virtual void DoInitialize (void);

private:

  //process one packet from upper layers. Note that we cannot use the addresses in parameters since they are MAC-layer addresses.
  //Otherwise, we cannot assign multiple XGEM ports to one network interface.
  //The main function is to put the packet into the corresponding queue. return false if the queue is full.
  virtual bool DoSend (const Ptr<Packet>& packet, const Address& dest, uint16_t protocolNumber);  
  virtual bool DoSendFrom (const Ptr<Packet>& packet, const Address& source, const Address& dest, uint16_t protocolNumber);

  /**
   * \brief generate one downstream frame per 125 micro-second and send to ONUs. started in DoStart ();
   */
  void SendDownstreamFrameToChannelPeriodically ( );

private:
  std::vector< Ptr<Ngpon2Channel> > m_wdmChannel; //the channel that this netdevice is attached to // nkym

  Ptr<Ngpon2OltConnManager> m_oltConnManager;
  std::vector< Ptr<Ngpon2OltDsScheduler> > m_oltDsScheduler;
  std::vector< Ptr<Ngpon2OltDbaEngine> > m_oltDbaEngine;
  std::vector< Ptr<Ngpon2OltFramingEngine> > m_oltFramingEngine;
  std::vector< Ptr<Ngpon2OltPloamEngine> > m_oltPloamEngine;
  std::vector< Ptr<Ngpon2OltPhyAdapter> > m_oltPhyAdapter;
  std::vector< Ptr<Ngpon2OltXgemEngine> > m_oltXgemEngine;
  std::vector< Ptr<Ngpon2OltOmciEngine> > m_oltOmciEngine;
  Ptr<Ngpon2OltDwaEngine> m_oltDwaEngine;
  Ptr<Ngpon2OltDbaMonitor> m_oltDbaMonitor;
  Ptr<Ngpon2OltDwaMonitor> m_oltDwaMonitor;
  Ptr<Ngpon2OltTrafficMonitor> m_oltTrafficMonitor;

  TracedCallback<Ptr<const Ngpon2DsFrame>, Time > m_phyTxEndTrace;
  TracedCallback<Ptr<const Packet>, Time > m_phyRxEndTrace;
};




///////////////////////////////////////////////////INLINE FUNCTIONS

inline const Ptr<Ngpon2OltConnManager>& 
Ngpon2OltNetDevice::GetConnManager ( ) const
{
  NS_ASSERT_MSG((m_oltConnManager!=0), "ConnManager has not been set yet.");
  return m_oltConnManager;
}
inline void 
Ngpon2OltNetDevice::SetConnManager (const Ptr<Ngpon2OltConnManager>& oltConnManager)
{
  m_oltConnManager = oltConnManager;
}

inline const Ptr<Ngpon2OltDsScheduler>&
Ngpon2OltNetDevice::GetDsScheduler (uint8_t channelId) const
{
  NS_ASSERT_MSG((m_oltDsScheduler.at(channelId)!=0), "Downstream Scheduler has not been set yet.");
  return m_oltDsScheduler.at(channelId);
}
inline void 
Ngpon2OltNetDevice::SetDsScheduler (const Ptr<Ngpon2OltDsScheduler>& oltDsScheduler)
{
  m_oltDsScheduler.push_back(oltDsScheduler);
}

inline const Ptr<Ngpon2OltDbaEngine>& 
Ngpon2OltNetDevice::GetDbaEngine (uint8_t channelId) const
{
  NS_ASSERT_MSG((m_oltDbaEngine.at(channelId)!=0), "Dba Engine has not been set yet.");
  return m_oltDbaEngine.at(channelId);
}
inline void 
Ngpon2OltNetDevice::SetDbaEngine (const Ptr<Ngpon2OltDbaEngine>& oltDbaEngine)
{
  m_oltDbaEngine.push_back(oltDbaEngine);
}

inline const Ptr<Ngpon2OltPloamEngine>& 
Ngpon2OltNetDevice::GetPloamEngine (uint8_t channelId) const
{
  NS_ASSERT_MSG((m_oltPloamEngine.at(channelId)!=0), "Ploam Engine has not been set yet.");
  return m_oltPloamEngine.at(channelId);
}
inline void 
Ngpon2OltNetDevice::SetPloamEngine (const Ptr<Ngpon2OltPloamEngine>& oltPloamEngine)
{
  m_oltPloamEngine.push_back(oltPloamEngine);
}

inline const Ptr<Ngpon2OltFramingEngine>& 
Ngpon2OltNetDevice::GetFramingEngine (uint8_t channelId) const
{
  NS_ASSERT_MSG((m_oltFramingEngine.at(channelId)!=0), "Framing Engine has not been set yet.");
  return m_oltFramingEngine.at(channelId);
}
inline void 
Ngpon2OltNetDevice::SetFramingEngine (const Ptr<Ngpon2OltFramingEngine>& oltFramingEngine)
{
  m_oltFramingEngine.push_back(oltFramingEngine);
}

inline void 
Ngpon2OltNetDevice::SetPhyAdapter (const Ptr<Ngpon2OltPhyAdapter>& phyAdapter)
{
  m_oltPhyAdapter.push_back(phyAdapter);
}
inline const Ptr<Ngpon2OltPhyAdapter>& 
Ngpon2OltNetDevice::GetPhyAdapter (uint8_t channelId) const
{
  NS_ASSERT_MSG((m_oltPhyAdapter.at(channelId)!=0), "Phy Adapter has not been set yet.");
  return m_oltPhyAdapter.at(channelId);
}

inline void 
Ngpon2OltNetDevice::SetXgemEngine (const Ptr<Ngpon2OltXgemEngine>& engine)
{
  m_oltXgemEngine.push_back(engine);
}
inline const Ptr<Ngpon2OltXgemEngine>& 
Ngpon2OltNetDevice::GetXgemEngine (uint8_t channelId) const
{
  NS_ASSERT_MSG((m_oltXgemEngine.at(channelId)!=0), "Xgem engine has not been set yet.");
  return m_oltXgemEngine.at(channelId);
}

inline void 
Ngpon2OltNetDevice::SetOmciEngine (const Ptr<Ngpon2OltOmciEngine>& engine)
{
  m_oltOmciEngine.push_back(engine);
}
inline const Ptr<Ngpon2OltOmciEngine>& 
Ngpon2OltNetDevice::GetOmciEngine (uint8_t channelId) const
{
  NS_ASSERT_MSG((m_oltOmciEngine.at(channelId)!=0), "Omci engine has not been set yet.");
  return m_oltOmciEngine.at(channelId);
}

inline const Ptr<Ngpon2OltDwaEngine>& 
Ngpon2OltNetDevice::GetDwaEngine ( ) const
{ 
  NS_ASSERT_MSG((m_oltDwaEngine!=0), "Dwa Engine has not been set yet.");
  return m_oltDwaEngine;
}
inline void 
Ngpon2OltNetDevice::SetDwaEngine (const Ptr<Ngpon2OltDwaEngine>& oltDwaEngine)
{
  m_oltDwaEngine = oltDwaEngine;
}

inline const Ptr<Ngpon2OltDbaMonitor>& 
Ngpon2OltNetDevice::GetDbaMonitor ( ) const
{ 
  NS_ASSERT_MSG((m_oltDbaMonitor!=0), "Dba Monitor has not been set yet.");
  return m_oltDbaMonitor;
}
inline void 
Ngpon2OltNetDevice::SetDbaMonitor (const Ptr<Ngpon2OltDbaMonitor>& oltDbaMonitor)
{
  m_oltDbaMonitor = oltDbaMonitor;
}

inline const Ptr<Ngpon2OltDwaMonitor>& 
Ngpon2OltNetDevice::GetDwaMonitor ( ) const
{ 
  NS_ASSERT_MSG((m_oltDwaMonitor!=0), "Dwa Monitor has not been set yet.");
  return m_oltDwaMonitor;
}
inline void 
Ngpon2OltNetDevice::SetDwaMonitor (const Ptr<Ngpon2OltDwaMonitor>& oltDwaMonitor)
{
  m_oltDwaMonitor = oltDwaMonitor;
}

inline const Ptr<Ngpon2OltTrafficMonitor>& 
Ngpon2OltNetDevice::GetTrafficMonitor ( ) const
{ 
  NS_ASSERT_MSG((m_oltTrafficMonitor!=0), "Traffic Monitor has not been set yet.");
  return m_oltTrafficMonitor;
}
inline void 
Ngpon2OltNetDevice::SetTrafficMonitor (const Ptr<Ngpon2OltTrafficMonitor>& oltTrafficMonitor)
{
  m_oltTrafficMonitor = oltTrafficMonitor;
}

inline const Ptr<Ngpon2Channel>& 
Ngpon2OltNetDevice::GetChannel (uint8_t channelId) const
{
  NS_ASSERT_MSG((m_wdmChannel.at(channelId)!=0), "Channel has not been set yet.");
  return m_wdmChannel.at(channelId);
}

inline void 
Ngpon2OltNetDevice::SetWdmChannel (const Ptr<Ngpon2Channel>& ngpon2Channel)
{
  m_wdmChannel.push_back(ngpon2Channel);
}

inline Ptr<Channel> 
Ngpon2OltNetDevice::GetChannel ( ) const
{
  
  const Ptr<Channel>& ch = DynamicCast<Channel, Ngpon2Channel>(m_wdmChannel.at(0));
  return ch;
  
  //const Ptr<Ngpon2Channel>& ch =  DynamicCast<Ngpon2Channel, Channel>(m_device->GetChannel (m_channelId));
//  NS_ASSERT_MSG((m_wdmChannel.at(channelId)!=0), "Channel has not been set yet.");
//  return m_wdmChannel.at(0);
}




}; //namespace ns3
#endif /* NGPON2_OLT_NET_DEVICE_H */
