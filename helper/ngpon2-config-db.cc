/* -*- Mode:C++; c-file-style:"gnu"; indent-tabs-mode:nil; -*- */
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

#include "ngpon2-config-db.h"

#include "ns3/ngpon2-burst-profile.h"




namespace ns3 {

Ngpon2ConfigDb::Ngpon2ConfigDb()
{
  m_ponId = DEFAULT_PON_ID;

  //m_oltDbaEngineTypeIdStr = DEFAULT_NGPON2_OLT_DBA_ENGINE_TYPEID_STR;
  m_oltDbaEngineTypeIdStr.insert( std::make_pair(0, DEFAULT_NGPON2_OLT_DBA_ENGINE_TYPEID_STR) );
  m_oltDbaEngineTypeIdStr.insert( std::make_pair(1, DEFAULT_NGPON2_OLT_DBA_ENGINE_TYPEID_STR) );
  m_oltDbaEngineTypeIdStr.insert( std::make_pair(2, DEFAULT_NGPON2_OLT_DBA_ENGINE_TYPEID_STR) );
  m_oltDbaEngineTypeIdStr.insert( std::make_pair(3, DEFAULT_NGPON2_OLT_DBA_ENGINE_TYPEID_STR) );
  m_oltDwaEngineTypeIdStr = DEFAULT_NGPON2_OLT_DWA_ENGINE_TYPEID_STR;
  m_oltDsSchedulerTypeIdStr = DEFAULT_NGPON2_OLT_DS_SCHEDULER_TYPEID_STR;

  m_allocateIds4Speed = true;
  
  m_onuUsSchedulerTypeIdStr = DEFAULT_NGPON2_ONU_US_SCHEDULER_TYPEID_STR;

  m_profilePreambleLen = Ngpon2BurstProfile::PSBU_PREAMBLE_DEFAULT_LEN;
  m_profileDelimiterLen = Ngpon2BurstProfile::PSBU_DELIMITER_DEFAULT_LEN;
  m_profileFec = true;

  m_channelTypeIdStr = DEFAULT_NGPON2_CHANNEL_TYPEID_STR;

  m_queueTypeIdStr = DEFAULT_NGPON2_QUEUE_TYPEID_STR;

  m_qosParametersTypeIdStr = DEFAULT_NGPON2_QOS_PARAMETERS_TYPEID_STR;

  m_oltNetmaskLen = DEFAULT_OLT_NETMASK_LEN;
  m_onuNetmaskLen = DEFAULT_ONU_NETMASK_LEN; 

  m_addressFirstByteNgpon2 = DEFAULT_IP_ADDRESS_FIRST_BYTE_NGPON2;
  m_addressFirstByteOnus = DEFAULT_IP_ADDRESS_FIRST_BYTE_ONUS;
}

Ngpon2ConfigDb::~Ngpon2ConfigDb()
{
}




void 
Ngpon2ConfigDb::SetPonId (uint64_t ponId)
{
  m_ponId = ponId;
}

void 
Ngpon2ConfigDb::SetOltDbaEngineTypeIdStr (uint8_t channelId, std::string typeId)
{
  m_oltDbaEngineTypeIdStr[channelId] = typeId;
}

void 
Ngpon2ConfigDb::SetOltDwaEngineTypeIdStr (std::string typeId)
{
  m_oltDwaEngineTypeIdStr = typeId;
}

  void 
Ngpon2ConfigDb::SetOltDsSchedulerTypeIdStr (std::string typeId)
{
  m_oltDsSchedulerTypeIdStr = typeId;
}

void 
Ngpon2ConfigDb::SetAllocateIds4Speed (bool speed)
{
  m_allocateIds4Speed = speed;
}

void 
Ngpon2ConfigDb::SetOnuUsSchedulerTypeIdStr (std::string typeId)
{
  m_onuUsSchedulerTypeIdStr = typeId;
}

void 
Ngpon2ConfigDb::SetProfilePreambleLen (uint16_t len)
{
  m_profilePreambleLen = len;
}
void 
Ngpon2ConfigDb::SetProfileDelimiterLen (uint16_t len)
{
  m_profileDelimiterLen = len;
}
void 
Ngpon2ConfigDb::SetProfileFec (bool fec)
{
  m_profileFec = fec;
}

void 
Ngpon2ConfigDb::SetChannelTypeIdStr (std::string typeId)
{
  m_channelTypeIdStr = typeId;
}
void 
Ngpon2ConfigDb::SetOltNetmaskLen (uint8_t len)
{
  NS_ASSERT_MSG(((m_oltNetmaskLen >= 8) && (m_oltNetmaskLen<=16)), "OLT Netmask length should be in the range of [8, 16].");
  m_oltNetmaskLen = len;
}
void 
Ngpon2ConfigDb::SetOnuNetmaskLen (uint8_t len)
{
  NS_ASSERT_MSG(((m_onuNetmaskLen > 16) && (m_oltNetmaskLen<=28)), "ONU Netmask length should in the range of (16, 28].");
  m_onuNetmaskLen = len;
}

void 
Ngpon2ConfigDb::SetIpAddressFirstByteForNgpon2 (uint8_t firstByte)
{
  m_addressFirstByteNgpon2 = firstByte;
}

void 
Ngpon2ConfigDb::SetIpAddressFirstByteForOnus (uint8_t firstByte)
{
  m_addressFirstByteOnus = firstByte;
}

}//namespace ns3
