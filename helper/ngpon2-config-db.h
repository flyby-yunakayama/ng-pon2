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

#ifndef NGPON2_CONFIG_DB_H
#define NGPON2_CONFIG_DB_H

#include <stdint.h>
#include <string>
#include <map>

#define DEFAULT_NGPON2_OLT_DBA_ENGINE_TYPEID_STR          "ns3::Ngpon2OltDbaEngineRoundRobin"
#define DEFAULT_NGPON2_OLT_DWA_ENGINE_TYPEID_STR          "ns3::Ngpon2OltDwaEngineFixedRoundRobin"
#define DEFAULT_NGPON2_OLT_DS_SCHEDULER_TYPEID_STR        "ns3::Ngpon2OltDsSchedulerRoundRobin"
#define NGPON2_OLT_CONN_MANAGER_FLEXIBLE_TYPEID_STR       "ns3::Ngpon2OltConnManagerFlexible"
#define NGPON2_OLT_CONN_MANAGER_SPEED_TYPEID_STR          "ns3::Ngpon2OltConnManagerSpeed"

#define NGPON2_ONU_CONN_MANAGER_FLEXIBLE_TYPEID_STR       "ns3::Ngpon2OnuConnManagerFlexible"
#define NGPON2_ONU_CONN_MANAGER_SPEED_TYPEID_STR          "ns3::Ngpon2OnuConnManagerSpeed"

#define DEFAULT_NGPON2_ONU_US_SCHEDULER_TYPEID_STR        "ns3::Ngpon2OnuUsSchedulerRoundRobin"

#define DEFAULT_NGPON2_CHANNEL_TYPEID_STR                 "ns3::Ngpon2Channel"

#define DEFAULT_NGPON2_QUEUE_TYPEID_STR                   "ns3::Ngpon2FifoQueue"
#define DEFAULT_NGPON2_QOS_PARAMETERS_TYPEID_STR          "ns3::Ngpon2QosParameters"

#define DEFAULT_OLT_NETMASK_LEN                           16
#define DEFAULT_ONU_NETMASK_LEN                           24
#define DEFAULT_IP_ADDRESS_FIRST_BYTE_NGPON2              10   //"10.0.*.*"
#define DEFAULT_IP_ADDRESS_FIRST_BYTE_ONUS               172  //"172.onuid.*"




namespace ns3 {

/**
 * \brief a database used to hold the configuration of the ngpon2 network
 *
 */
class Ngpon2ConfigDb
{

friend class Ngpon2Helper;

private:
  const static uint64_t DEFAULT_PON_ID = 1;

public:
  /**
   * \brief constructor
   */
  Ngpon2ConfigDb ();
  virtual ~Ngpon2ConfigDb ();

  void SetPonId (uint64_t ponId);
  void SetOltDbaEngineTypeIdStr (uint8_t channelId, std::string typeId);
  void SetOltDwaEngineTypeIdStr (std::string typeId);
  void SetOltDsSchedulerTypeIdStr (std::string typeId);

  void SetAllocateIds4Speed (bool speed);

  void SetOnuUsSchedulerTypeIdStr (std::string typeId);

  void SetProfilePreambleLen (uint16_t len);
  void SetProfileDelimiterLen (uint16_t len);
  void SetProfileFec (bool fec);


  void SetChannelTypeIdStr (std::string typeId);

  void SetQueueTypeIdStr (std::string typeId);

  void SetQosParametersTypeIdStr (std::string typeId);

  void SetOltNetmaskLen (uint8_t len);

  void SetOnuNetmaskLen (uint8_t len);

  void SetIpAddressFirstByteForOnus (uint8_t firstByte);

  void SetIpAddressFirstByteForNgpon2 (uint8_t firstByte);


private:

  uint64_t m_ponId;                                       //Pon-ID

  std::map<uint8_t, std::string> m_oltDbaEngineTypeIdStr; //Type Id string of the dba engine used by the OLT
  std::string m_oltDwaEngineTypeIdStr;                    //Type Id string of the dwa engine used by the OLT
  std::string m_oltDsSchedulerTypeIdStr;                  //Type Id string of the ds scheduler used by the OLT

  bool m_allocateIds4Speed;

  std::string m_onuUsSchedulerTypeIdStr;                  //Type Id string of the per Alloc-ID us scheduler used by the ONU

  uint16_t m_profilePreambleLen;                          //burst profile parameters
  uint16_t m_profileDelimiterLen;
  bool m_profileFec;

  std::string m_channelTypeIdStr;                         //Type Id string of the ngpon2 channel

  std::string m_queueTypeIdStr;                           //Type Id string of the tx-queue used by a conection at sender-side

  std::string m_qosParametersTypeIdStr;                   //Type Id string of the qos parameters used by a conection

  uint8_t m_oltNetmaskLen;                                //Netmask length for the whole Ngpon2 network (OLT, ONUs, and computers connected to ONUs.)
  uint8_t m_onuNetmaskLen;                                //Netmask length for the network that are composed by one ONU and computers connected to this ONU.

  uint16_t m_addressFirstByteNgpon2;                      //First byte of the IP address for Ngpon2 network (Olt + Onus).
  uint16_t m_addressFirstByteOnus;                        //First byte of the IP address for networks connected to the Internet through ONUs. (FirstByte.onu_id.computer)

};




}//namespace ns3

#endif /* NGPON2_CONFIG_DB_H */
