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

#ifndef NGPON2_ID_ALLOCATOR_SPEED_H
#define NGPON2_ID_ALLOCATOR_SPEED_H

#include <vector>

#include "ngpon2-id-allocator.h"

namespace ns3 {

/**
 * \brief a database used to hold the configuration of the ngpon2 network
 *
 */
class Ngpon2IdAllocatorSpeed : public Ngpon2IdAllocator
{

public:
  /**
   * \brief constructor
   */
  Ngpon2IdAllocatorSpeed (uint8_t onuNetmaskLen);
  virtual ~Ngpon2IdAllocatorSpeed ();


  virtual uint16_t GetOneNewAllocId (uint16_t onuId);

  virtual uint16_t GetOneNewUpstreamPortId (uint16_t onuId, const Address& addr);

  virtual uint16_t GetOneNewDownstreamPortId (uint16_t onuId, const Address& addr);

  virtual uint16_t GetOneNewBroadcastDownstreamPortId (const Address& addr);

private:
  std::vector<uint16_t> m_nextAllocIds;
  uint16_t m_nextBroadcastPortIndex;
};

///////////////////////////////////////////////INLINE Functions

}//namespace ns3

#endif /* NGPON2_ID_ALLOCATOR_H */
