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

#ifndef NGPON2_ONU_ENGINE_H
#define NGPON2_ONU_ENGINE_H

#include "ns3/ptr.h"
#include "ns3/object.h"




namespace ns3 {

class Ngpon2OnuNetDevice;

/**
 * \ingroup ngpon2
 * \brief one parent class for all engines of Ngpon2OnuNetDevice. It mainly holds one pointer to the network device.
 */
class Ngpon2OnuEngine : public Object
{
public:

  /**
   * \brief Constructor
   */
  Ngpon2OnuEngine ();
  virtual ~Ngpon2OnuEngine ();

  ////////////////////////////////////////////////Ngpon2NetDevice accessor
  void SetNgpon2OnuNetDevice (const Ptr<Ngpon2OnuNetDevice>& device);
  const Ptr<Ngpon2OnuNetDevice>& GetNgpon2OnuNetDevice ( );

  ///////////////////////////////////////////////////required by NS-3
  static TypeId GetTypeId (void);
  virtual TypeId GetInstanceTypeId (void) const;

protected:
  Ptr<Ngpon2OnuNetDevice> m_device;
  /* more variables may be needed */

};

}; // namespace ns3

#endif // NGPON2_ONU_ENGINE_H
