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

#ifndef NGPON2_HELPER_H
#define NGPON2_HELPER_H

#include "ns3/config.h"
#include "ns3/packet.h"
#include "ns3/trace-helper.h"

#include "ns3/ngpon2-channel.h"
#include "ns3/ngpon2-net-device.h"
#include "ns3/ngpon2-olt-net-device.h"
#include "ns3/ngpon2-onu-net-device.h"

#include "ngpon2-config-db.h"
#include "ngpon2-id-allocator.h"

namespace ns3 {

class Node;

/**
 * \brief Build a set of Ngpon2NetDevice objects
 *
 * Normally we eschew multiple inheritance, however, the classes 
 * PcapUserHelperForDevice and AsciiTraceUserHelperForDevice are
 * "mixins".
 */
class Ngpon2Helper : public PcapHelperForDevice, public AsciiTraceHelperForDevice
{
public:
  const static uint8_t NUMBER_OF_CHANNEL = 4; // number of channel
  
  /**
   * Create a Ngpon2Helper to make life easier when creating point to
   * point networks.
   */
  Ngpon2Helper ();
  virtual ~Ngpon2Helper ();

  Ngpon2ConfigDb& GetConfigDb () { return m_configDb; }

  //initialize object factories based on typeid strings in Ngpon2ConfigDb
  void InitializeObjectFactories (void);

  //Set attributes of ngpon2 channel
  void SetChannelAttribute (std::string n1, const AttributeValue &v1);

  //Set attributes of ngpon2 phy
  void SetPhyAttribute (std::string n1, const AttributeValue &v1);




  ///////////////////////////////////////////////////////////////////////////
  // Before installing ngpon2 netdevices to nodes, object factories must be 
  // configured through Ngpon2ConfigDb and initialized. channel attributes 
  // should also be set before that.
  ///////////////////////////////////////////////////////////////////////////

  /**
   * \brief install ngpon2 network device on the corresponding nodes
   * \return the container that holds the ngpon2 network devices. The first one is Ngpon2OltNetDevice.
   * \param nodes that are part of the Ngpon2 network. The first node acts as the OLT.
   */
  NetDeviceContainer Install (NodeContainer nodes);

  //produce Ip address netmask based on netmask length.
  std::string GetOnuAddressNetmask ();
  std::string GetOltAddressNetmask ();
  //produce Ip address netmask based on netmask length.
  std::string GetIpAddressNetmask (uint8_t netmaskLen);

  //produce Ip address base to assign IP address for OLT and ONUs.
  std::string GetNgpon2IpAddressBase ( );
  //produce Ip address base to assign IP address for the network segment connected through this onu.
  std::string GetOnuIpAddressBase (Ptr<Ngpon2OnuNetDevice> onuDevice);
  std::string GetIpAddressBase (uint16_t firstByte, uint16_t netid, uint8_t netmaskLen);

  //Set attributes of the per xgem-port tx-queue 
  void SetQueueAttribute (std::string n1, const AttributeValue &v1);

  //Set attributes of the per xgem-port qos parameters 
  void SetQosParametersAttribute (std::string n1, const AttributeValue &v1);




  ///////////////////////////////////////////////////////////////////////////
  // Before calling the following functions to add alloc-id and xgem port, 
  // queue and qos parameters related attributes should be configured first.
  ///////////////////////////////////////////////////////////////////////////

  /**
   * \brief Add one T-CONT between the OLT and one ONU
   * \return Alloc-ID of the just added T-CONT
   * \param onuDevice the ONU that this T-CONT belongs to
   * \param oltDevice the OLT
   */
  uint16_t AddOneTcontForOnu (Ptr<Ngpon2OnuNetDevice> onuDevice, Ptr<Ngpon2OltNetDevice> oltDevice);

  /**
   * \brief Add one upstream xgem-port between the OLT and one ONU for one computer connected to this ONU
   * \return ID of the just added xgem-port
   * \param onuDevice the ONU that this computer is connected
   * \param oltDevice the OLT
   * \param allocId the ID of the T-CONT that this xgem-port belongs to
   * \param addr IP address of this computer
   */
  uint16_t AddOneUpstreamConnectionForOnu (Ptr<Ngpon2OnuNetDevice> onuDevice, Ptr<Ngpon2OltNetDevice> oltDevice, uint16_t allocId, const Address& addr);

  /**
   * \brief Add one downstream xgem-port between the OLT and one ONU for one computer connected to this ONU
   * \return ID of the just added xgem-port
   * \param onuDevice the ONU that this computer is connected
   * \param oltDevice the OLT
   * \param addr IP address of this computer
   */
  uint16_t AddOneDownstreamConnectionForOnu (Ptr<Ngpon2OnuNetDevice> onuDevice, Ptr<Ngpon2OltNetDevice> oltDevice, const Address& addr);

  /**
   * \brief Add OMCI channels (xgem ports and ALLOC-ID) between the OLT and one ONU
   * \param onuDevice the ONU that this OMCI channels belong to
   * \param oltDevice the OLT
   */
  void AddOmciConnectionsForOnu (Ptr<Ngpon2OnuNetDevice> onuDevice, Ptr<Ngpon2OltNetDevice> oltDevice);

  /**
   * \brief Add one broadcast downstream xgem-port between the OLT and all ONUs. 
   *        Note that broadcast connections must be added after all onus have been added to the network.
   * \return ID of the just added xgem-port
   * \param oltDevice the OLT
   * \param addr IP address for the broadcast traffics
   */
  uint16_t AddOneBroadcastDownstreamConnection (Ptr<Ngpon2OltNetDevice> oltDevice, const Address& addr);

  /**
   * \brief Start OLT traffic monitor. 
   * 
   */
  void StartOltTrafficMonitor (Ptr<Ngpon2OltNetDevice> oltDevice);

  /**
   * \brief Start ONU traffic monitor. 
   * 
   */
  void StartOnuTrafficMonitor (Ptr<Ngpon2OnuNetDevice> onuDevice);

  /**
   * \brief Enable pcap output the indicated net device.
   *
   * NetDevice-specific implementation mechanism for hooking the trace and
   * writing to the trace file.
   *
   * \param prefix Filename prefix to use for pcap files.
   * \param nd Net device for which you want to enable tracing.
   * \param promiscuous If true capture all possible packets available at the device.
   * \param explicitFilename Treat the prefix as an explicit filename if true
   */
  virtual void EnablePcapInternal (std::string prefix, Ptr<NetDevice> nd, bool promiscuous, bool explicitFilename);

  /**
   * \brief Enable ascii trace output on the indicated net device.
   * \internal
   *
   * NetDevice-specific implementation mechanism for hooking the trace and
   * writing to the trace file.
   *
   * \param stream The output stream object to use when logging ascii traces.
   * \param prefix Filename prefix to use for ascii trace files.
   * \param nd Net device for which you want to enable tracing.
   * \param explicitFilename Treat the prefix as an explicit filename if true
   *
   */
  virtual void EnableAsciiInternal (
    Ptr<OutputStreamWrapper> stream,
    std::string prefix,
    Ptr<NetDevice> nd,
    bool explicitFilename);




private:

  //create one ngpon2 channel
  Ptr<Ngpon2Channel> CreateNgpon2Channel (uint8_t channelId);

  //create Ngpon2OltNetDevice and its engines
  Ptr<Ngpon2OltNetDevice> CreateNgpon2OltNetDeviceAndEngines (void);

  //create Ngpon2OnuNetDevice and its engines
  Ptr<Ngpon2OnuNetDevice> CreateNgpon2OnuNetDeviceAndEngines (void);

  //attach Ngpon2OltNetDevice to the channel
  void AttachOltToPonChannel (Ptr<Ngpon2Channel> ch, Ptr<Ngpon2OltNetDevice> oltDevice);

  //attach Ngpon2OnuNetDevice to the channel
  void AttachOnuToPonChannel (Ptr<Ngpon2Channel> ch, Ptr<Ngpon2OnuNetDevice> onuDevice);

  //add the onu-related information at OLT-side
  void AddOnuToOlt (Ptr<Ngpon2OnuNetDevice> onuDevice, Ptr<Ngpon2OltNetDevice> oltDevice);

  //attach basic channel to device
  void AttachBasicChannel (Ptr<Ngpon2Channel> ch, Ptr<Ngpon2OltNetDevice> oltDevice, Ptr<Ngpon2OnuNetDevice> onuDevice);

  //add one ALLOC-ID for one ONU. Note that allocId is from Ngpon2IdAllocator.
  void AddOneTcontForOnu (Ptr<Ngpon2OnuNetDevice> onuDevice, Ptr<Ngpon2OltNetDevice> oltDevice, uint16_t allocId);

  //add one upstream xgem-port for the computer that connects to one ONU. allocId is from previous call for adding T-CONT and portId is from Ngpon2IdAllocator.
  void AddOneUpstreamConnectionForOnu (Ptr<Ngpon2OnuNetDevice> onuDevice, Ptr<Ngpon2OltNetDevice> oltDevice, uint16_t allocId, const Address& addr, uint16_t portId);

  //add one downstream xgem-port for the computer that connects to one ONU. portId is from Ngpon2IdAllocator.
  void AddOneDownstreamConnectionForOnu (Ptr<Ngpon2OnuNetDevice> onuDevice, Ptr<Ngpon2OltNetDevice> oltDevice, const Address& addr, uint16_t portId);




private:

  Ngpon2ConfigDb m_configDb;                //hold the configuration-related information
  Ngpon2IdAllocator* m_idAllocator;          //one singleton used to allocate IDs (xgem-port, alloc-id, onu-id, etc.)

  //Object factories for setting the attributes and creating objects
  ObjectFactory m_channelFactory;

  ObjectFactory m_oltDbaEngineFactory;
  ObjectFactory m_oltDwaEngineFactory;
  ObjectFactory m_oltDsSchedulerEngineFactory;
  ObjectFactory m_oltConnManagerEngineFactory;

  ObjectFactory m_onuConnManagerEngineFactory;
  ObjectFactory m_onuUsSchedulerEngineFactory;

  ObjectFactory m_queueFactory;
  ObjectFactory m_qosParametersFactory;
};

}//namespace ns3

#endif /* NGPON2_HELPER_H */
