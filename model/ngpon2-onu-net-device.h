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

#ifndef NGPON2_ONU_NET_DEVICE_H
#define NGPON2_ONU_NET_DEVICE_H

#include <vector>

#include "ns3/simulator.h"
#include "ns3/packet.h"
#include "ns3/address.h"

#include "ngpon2-net-device.h"
#include "ngpon2-onu-conn-manager.h"
#include "ngpon2-onu-ploam-engine.h"
#include "ngpon2-onu-omci-engine.h"

#include "ngpon2-onu-xgem-engine.h"
#include "ngpon2-onu-dba-engine.h"
#include "ngpon2-onu-framing-engine.h"
#include "ngpon2-onu-phy-adapter.h"
#include "ngpon2-onu-dwa-engine.h"
#include "ngpon2-onu-dba-monitor.h"
#include "ngpon2-onu-dwa-monitor.h"
#include "ngpon2-onu-traffic-monitor.h"

#include "ngpon2-tcont-onu.h"
#include "ngpon2-fs-us-burst.h"
#include "ngpon2-fs-ds-header.h"
#include "ngpon2-link-info.h"

#include "ngpon2-channel.h"




namespace ns3{

/**
 * \ingroup ngpon2
 * \brief The NG-PON2 net device at ONU-side. It is the main class for ONU that interacts with upper layers and the optical distribution channel (through Ngpon2Phy).
 *
 */

class Ngpon2OnuNetDevice : public Ngpon2NetDevice
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OnuNetDevice ( );
  virtual ~Ngpon2OnuNetDevice ( );

  /**
   * \brief receive one downstream frame from ngpon2 channel. Inherited from PonNetDevice
   */
  virtual void ReceivePonFrameFromChannel (const Ptr<PonFrame>& frame);

  /**
   * \brief produce and transmit one upstream burst based on BWmap received previously. 
   *        this function will be scheduled when ONU processes BWmap through its DBA engine.
   * \param map the BWmap in which this burst is scheduled
   * \param first the index of the first T-CONT (belonging to this burst) in the BWmap
   */
  void ProduceAndTransmitUsBurst (const Ptr<Ngpon2FsBwmap>& map, uint16_t first);

  ////////////////////////////////////////////////////Member variable accessor
  uint16_t GetOnuId ( ) const; 
  void SetOnuId (uint16_t id);

  const Ptr<Ngpon2OnuConnManager>& GetConnManager ( ) const; 
  void SetConnManager (const Ptr<Ngpon2OnuConnManager>& onuConnManager);

  const Ptr<Ngpon2OnuDbaEngine>& GetDbaEngine ( ) const; 
  void SetDbaEngine (const Ptr<Ngpon2OnuDbaEngine>& onuDbaEngine);

  const Ptr<Ngpon2OnuPloamEngine>& GetPloamEngine ( ) const; 
  void SetPloamEngine (const Ptr<Ngpon2OnuPloamEngine>& onuPloamEngine);

  const Ptr<Ngpon2OnuFramingEngine>& GetFramingEngine ( ) const; 
  void SetFramingEngine (const Ptr<Ngpon2OnuFramingEngine>& onuFramingEngine);

  void SetPhyAdapter (const Ptr<Ngpon2OnuPhyAdapter>& phy);
  const Ptr<Ngpon2OnuPhyAdapter>& GetPhyAdapter (uint8_t channelId) const;

  void SetXgemEngine (const Ptr<Ngpon2OnuXgemEngine>& engine);
  const Ptr<Ngpon2OnuXgemEngine>& GetXgemEngine ( ) const;

  void SetOmciEngine (const Ptr<Ngpon2OnuOmciEngine>& engine);
  const Ptr<Ngpon2OnuOmciEngine>& GetOmciEngine ( ) const;

  const Ptr<Ngpon2OnuDwaEngine>& GetDwaEngine ( ) const;
  void SetDwaEngine (const Ptr<Ngpon2OnuDwaEngine>& onuDwaEngine);

  const Ptr<Ngpon2OnuDbaMonitor>& GetDbaMonitor ( ) const;
  void SetDbaMonitor (const Ptr<Ngpon2OnuDbaMonitor>& onuDbaMonitor);

  const Ptr<Ngpon2OnuDwaMonitor>& GetDwaMonitor ( ) const;
  void SetDwaMonitor (const Ptr<Ngpon2OnuDwaMonitor>& onuDwaMonitor);

  const Ptr<Ngpon2OnuTrafficMonitor>& GetTrafficMonitor ( ) const;
  void SetTrafficMonitor (const Ptr<Ngpon2OnuTrafficMonitor>& onuTrafficMonitor);

  const Ptr<Ngpon2Channel>& GetChannel (uint8_t channelId) const;
  void SetWdmChannel (const Ptr<Ngpon2Channel>& ngpon2Channel);

  void SetChannelIndex (uint16_t index);
  uint16_t GetChannelIndex (uint8_t channelId);




  ////////////////////////////////////////////////required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;

private:

  //process one packet from upper layers. Note that we cannot use the addresses in parameters since they are MAC-layer addresses.
  //Otherwise, we cannot assign multiple XGEM ports to one network interface.
  //The main function is to put the packet into the corresponding queue. return false if the queue is full.
  virtual bool DoSend (const Ptr<Packet>& packet, const Address& dest, uint16_t protocolNumber);    
  virtual bool DoSendFrom (const Ptr<Packet>& packet, const Address& source, const Address& dest, uint16_t protocolNumber);




private:
  std::vector< Ptr<Ngpon2Channel> > m_wdmChannel; //the channel that this netdevice is attached to // nkym
  std::vector<uint16_t> m_wdmChannelIndex;   //index of this interface on the channel. (used by onu only) // nkym

  Ptr<Ngpon2OnuConnManager> m_onuConnManager;
  Ptr<Ngpon2OnuDbaEngine> m_onuDbaEngine;

  Ptr<Ngpon2OnuPloamEngine> m_onuPloamEngine;
  Ptr<Ngpon2OnuFramingEngine> m_onuFramingEngine;

  std::vector< Ptr<Ngpon2OnuPhyAdapter> > m_onuPhyAdapter;

  Ptr<Ngpon2OnuXgemEngine> m_onuXgemEngine;
  Ptr<Ngpon2OnuOmciEngine> m_onuOmciEngine;

  Ptr<Ngpon2OnuDwaEngine> m_onuDwaEngine;
  Ptr<Ngpon2OnuDbaMonitor> m_onuDbaMonitor;
  Ptr<Ngpon2OnuDwaMonitor> m_onuDwaMonitor;
  Ptr<Ngpon2OnuTrafficMonitor> m_onuTrafficMonitor;

  uint16_t m_onuId;             //The ID of this ONU

  TracedCallback<const Ptr<const Packet>&, Time > m_phyRxEndTrace;
  TracedCallback<const Ptr<const Packet>&, Time > m_phyTxEndTrace;

};




//////////////////////////////////////////////INLINE functions

inline uint16_t 
Ngpon2OnuNetDevice::GetOnuId ( ) const
{
  return m_onuId;
}
inline void 
Ngpon2OnuNetDevice::SetOnuId (uint16_t id)
{
  m_onuId = id;
}

inline const Ptr<Ngpon2OnuConnManager>& 
Ngpon2OnuNetDevice::GetConnManager ( ) const
{
  NS_ASSERT_MSG((m_onuConnManager!=0), "ConnManager has not been set yet.");
  return m_onuConnManager;
}
inline void 
Ngpon2OnuNetDevice::SetConnManager (const Ptr<Ngpon2OnuConnManager>& onuConnManager)
{
  m_onuConnManager = onuConnManager;
}

inline const Ptr<Ngpon2OnuDbaEngine>& 
Ngpon2OnuNetDevice::GetDbaEngine ( ) const
{
  NS_ASSERT_MSG((m_onuDbaEngine!=0), "Dba Engine has not been set yet.");
  return m_onuDbaEngine;
}
inline void 
Ngpon2OnuNetDevice::SetDbaEngine (const Ptr<Ngpon2OnuDbaEngine>& onuDbaEngine)
{
  m_onuDbaEngine = onuDbaEngine;
}

inline const Ptr<Ngpon2OnuPloamEngine>& 
Ngpon2OnuNetDevice::GetPloamEngine ( ) const
{
  NS_ASSERT_MSG((m_onuPloamEngine!=0), "Ploam Engine has not been set yet.");
  return m_onuPloamEngine;
}
inline void 
Ngpon2OnuNetDevice::SetPloamEngine (const Ptr<Ngpon2OnuPloamEngine>& onuPloamEngine)
{
  m_onuPloamEngine = onuPloamEngine;
}

inline const Ptr<Ngpon2OnuFramingEngine>& 
Ngpon2OnuNetDevice::GetFramingEngine ( ) const
{
  NS_ASSERT_MSG((m_onuFramingEngine!=0), "Framing Engine has not been set yet.");
  return m_onuFramingEngine;
}
inline void 
Ngpon2OnuNetDevice::SetFramingEngine (const Ptr<Ngpon2OnuFramingEngine>& onuFramingEngine)
{
  m_onuFramingEngine = onuFramingEngine;
}

inline void 
Ngpon2OnuNetDevice::SetPhyAdapter (const Ptr<Ngpon2OnuPhyAdapter>& phyAdapter)
{
  m_onuPhyAdapter.push_back(phyAdapter);
}
inline const Ptr<Ngpon2OnuPhyAdapter>& 
Ngpon2OnuNetDevice::GetPhyAdapter (uint8_t channelId) const
{
  NS_ASSERT_MSG((m_onuPhyAdapter.at(channelId)!=0), "Phy Adapter has not been set yet.");
  return m_onuPhyAdapter.at(channelId);
}

inline void 
Ngpon2OnuNetDevice::SetXgemEngine (const Ptr<Ngpon2OnuXgemEngine>& engine)
{
  m_onuXgemEngine = engine;
}
inline const Ptr<Ngpon2OnuXgemEngine>& 
Ngpon2OnuNetDevice::GetXgemEngine ( ) const
{
  NS_ASSERT_MSG((m_onuXgemEngine!=0), "Xgem engine has not been set yet.");
  return m_onuXgemEngine;
}

inline void 
Ngpon2OnuNetDevice::SetOmciEngine (const Ptr<Ngpon2OnuOmciEngine>& engine)
{
  m_onuOmciEngine = engine;
}
inline const Ptr<Ngpon2OnuOmciEngine>& 
Ngpon2OnuNetDevice::GetOmciEngine ( ) const
{
  NS_ASSERT_MSG((m_onuOmciEngine!=0), "Omci engine has not been set yet.");
  return m_onuOmciEngine;
}

inline const Ptr<Ngpon2OnuDwaEngine>& 
Ngpon2OnuNetDevice::GetDwaEngine ( ) const
{
  NS_ASSERT_MSG((m_onuDwaEngine!=0), "Dwa Engine has not been set yet.");
  return m_onuDwaEngine;
}
inline void 
Ngpon2OnuNetDevice::SetDwaEngine (const Ptr<Ngpon2OnuDwaEngine>& onuDwaEngine)
{
  m_onuDwaEngine = onuDwaEngine;
}

inline const Ptr<Ngpon2OnuDbaMonitor>& 
Ngpon2OnuNetDevice::GetDbaMonitor ( ) const
{
  NS_ASSERT_MSG((m_onuDbaMonitor!=0), "Dba Monitor has not been set yet.");
  return m_onuDbaMonitor;
}
inline void 
Ngpon2OnuNetDevice::SetDbaMonitor (const Ptr<Ngpon2OnuDbaMonitor>& onuDbaMonitor)
{
  m_onuDbaMonitor = onuDbaMonitor;
}

inline const Ptr<Ngpon2OnuDwaMonitor>& 
Ngpon2OnuNetDevice::GetDwaMonitor ( ) const
{
  NS_ASSERT_MSG((m_onuDwaMonitor!=0), "Dwa Monitor has not been set yet.");
  return m_onuDwaMonitor;
}
inline void 
Ngpon2OnuNetDevice::SetDwaMonitor (const Ptr<Ngpon2OnuDwaMonitor>& onuDwaMonitor)
{
  m_onuDwaMonitor = onuDwaMonitor;
}

inline const Ptr<Ngpon2OnuTrafficMonitor>& 
Ngpon2OnuNetDevice::GetTrafficMonitor ( ) const
{
  NS_ASSERT_MSG((m_onuTrafficMonitor!=0), "Traffic Monitor has not been set yet.");
  return m_onuTrafficMonitor;
}
inline void 
Ngpon2OnuNetDevice::SetTrafficMonitor (const Ptr<Ngpon2OnuTrafficMonitor>& onuTrafficMonitor)
{
  m_onuTrafficMonitor = onuTrafficMonitor;
}

inline const Ptr<Ngpon2Channel>& 
Ngpon2OnuNetDevice::GetChannel (uint8_t channelId) const
{
  NS_ASSERT_MSG((m_wdmChannel.at(channelId)!=0), "Channel has not been set yet.");
  return m_wdmChannel.at(channelId);
}

inline void 
Ngpon2OnuNetDevice::SetWdmChannel (const Ptr<Ngpon2Channel>& ngpon2Channel)
{
  m_wdmChannel.push_back(ngpon2Channel);
}

inline void 
Ngpon2OnuNetDevice::SetChannelIndex (uint16_t index)
{
  m_wdmChannelIndex.push_back(index);
}

inline uint16_t 
Ngpon2OnuNetDevice::GetChannelIndex (uint8_t channelId)
{
  return m_wdmChannelIndex.at(channelId);
}




} //namespace ns3
#endif /* NGPON2_ONU_NET_DEVICE_H */
