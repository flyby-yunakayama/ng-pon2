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

#ifndef NGPON2_OLT_PLOAM_ENGINE_H
#define NGPON2_OLT_PLOAM_ENGINE_H

#include "ngpon2-olt-engine.h"
#include "ngpon2-fs-ploam.h"
#include "ngpon2-link-info.h"




namespace ns3 {

/**
 * \ingroup ngpon2
 * \brief The class used to instantiate PLOAM messages related functions of NG-PON2 at OLT side. It maintains the ONUs' related information.
 *        Currently, we just implement the interface for PLOAM messages.
 */
class Ngpon2OltPloamEngine : public Ngpon2OltEngine
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OltPloamEngine ();
  virtual ~Ngpon2OltPloamEngine ();


  ////////////////////////////////////////////////Main Functions
  /**
   * \brief receive and process one PLOAM message. 
   * \param msg the message to be processed
   * \param onuId the source ONU of this PLOAM message
   */
  void ReceivePloamMessage (const Ptr<Ngpon2FsPloam>& msg, uint16_t onuId);

  void ProcessPloamTuningResponse (const Ptr<Ngpon2FsPloam>& msg, uint16_t onuId);

  /**
   * \brief generate PLOAM message. 
   * \return the PLOAM message to be transmitted
   */  
  void GeneratePloamMessage (bool unicast, uint16_t onuId, uint8_t mtype, uint8_t *content);

  /**
   * \brief get all ploam messages to be transmitted. called by framing engine to fill PLOAM messages into the header
   */
  std::list< Ptr<Ngpon2FsPloam> >& GetPloamsForTransmit(void);

  ///////////////////////////////////////////////////////maintain linkinfo for ONUs (inline functions)
  void AddLinkInfo (const Ptr<Ngpon2LinkInfo>& linkInfo, uint16_t onuId);
  const Ptr<Ngpon2LinkInfo>& GetLinkInfo (uint16_t onuId);

  void SetChannelId (uint8_t channelId);

  uint8_t GetChannelId () const;




  ////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;




private:
  uint8_t m_channelId; // channel ID
  uint8_t m_ucSeqNo; // sequence number for unicast
  uint8_t m_bcSeqNo; // sequence number for broadcast

  std::vector< Ptr<Ngpon2LinkInfo> > m_linkInfos;     // the information related with the links between OLT and ONUs
                                                      // table index should equal to ONU ID.

  /* more variables may be needed */
  std::list< Ptr<Ngpon2FsPloam> > m_ploamMsgsToBroadcast;   //a list of ploam message whose destination is not a specific onu.

  std::list< Ptr<Ngpon2FsPloam> > m_ploamMsgsToBroadcastInCurrentFrame;   //a list of ploam message whose destination is not a specific onu.

  std::list< Ptr<Ngpon2FsPloam> > m_ploamMsgsToUnicast;

  std::list< Ptr<Ngpon2FsPloam> > m_ploamMsgsToUnicastInCurrentFrame;
};




////////////////////////////////////////////////////////////////////INLINE Functions
inline void 
Ngpon2OltPloamEngine::AddLinkInfo (const Ptr<Ngpon2LinkInfo>& linkInfo, uint16_t onuId)
{
  NS_ASSERT_MSG(onuId<m_linkInfos.size(),"Trying to set an out of bounds link info");
  m_linkInfos[onuId] = linkInfo;
}
inline const Ptr<Ngpon2LinkInfo>& 
Ngpon2OltPloamEngine::GetLinkInfo (uint16_t onuId)
{
  NS_ASSERT_MSG(onuId<m_linkInfos.size(),"Trying to get an out of bounds link info");
  return m_linkInfos[onuId];
}

inline void 
Ngpon2OltPloamEngine::SetChannelId (uint8_t channelId)
{
  m_channelId = channelId;
}

inline uint8_t 
Ngpon2OltPloamEngine::GetChannelId () const
{
  return m_channelId;
}

}; // namespace ns3

#endif // NGPON2_OLT_PLOAM_ENGINE_H
