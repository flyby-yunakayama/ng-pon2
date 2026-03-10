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

#ifndef NGPON2_ONU_PLOAM_ENGINE_H
#define NGPON2_ONU_PLOAM_ENGINE_H

#include "ngpon2-onu-engine.h"

#include "ngpon2-link-info.h"
#include "ngpon2-fs-ploam.h"




namespace ns3 {

class Ngpon2OnuNetDevice;

/**
 * \ingroup ngpon2
 * \brief The class used to instantiate PLOAM messages related functions of NG-PON2 at ONU side. It maintains the ONU's related information.
 *        Currently, we just implement the interface of this class.
 */
class Ngpon2OnuPloamEngine : public Ngpon2OnuEngine
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OnuPloamEngine ();
  ~Ngpon2OnuPloamEngine ();

  ////////////////////////////////////////////////////////////Main Functions
  /**
   * \brief receive and process one PLOAM message
   * \param msg the message to be processed
   */
  void ReceivePloamMessage (const Ptr<Ngpon2FsPloam>& msg);

  void ProcessPloamTuningControl (const Ptr<Ngpon2FsPloam>& msg);

  /**
   * \brief generate one PLOAM message. Note that this message is put into the queue of Ngpon2LinkInfo to be transmitted. 
   */  
  void GeneratePloamMessage (uint8_t mtype, uint8_t *content);

  /////////////////////////////////////////////////////Member variables accessors
  //INLINED Functions
  void SetLinkInfo (const Ptr<Ngpon2LinkInfo>& linkInfo);
  const Ptr<Ngpon2LinkInfo>& GetLinkInfo ();

  /////////////////////////////////////////////////////Functions required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;




private:
  uint8_t m_seqNo; // sequence number
  
  Ptr<Ngpon2LinkInfo> m_linkInfo;     //the information related with the link between OLT and this ONU

  /* more variables may be needed */

};




inline void 
Ngpon2OnuPloamEngine::SetLinkInfo (const Ptr<Ngpon2LinkInfo>& linkInfo)
{
  m_linkInfo = linkInfo;
}
inline const Ptr<Ngpon2LinkInfo>& 
Ngpon2OnuPloamEngine::GetLinkInfo ()
{
  NS_ASSERT_MSG((m_linkInfo!=0), "Link info has not been set yet.");
  return m_linkInfo;
}




}; // namespace ns3

#endif // NGPON2_ONU_PLOAM_ENGINE_H
