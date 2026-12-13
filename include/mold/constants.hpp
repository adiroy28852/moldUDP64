#pragma once
#include <cstddef>
#include <cstdint>

namespace mold{

inline constexpr std::size_t kSessionLen      = 10;
inline constexpr std::size_t kHeaderLen       = 20;			// session + seq + count
inline constexpr std::size_t kMsgLenField     = 2;
inline constexpr std::size_t kRequestLen      = 20;			// session + seq + req count

inline constexpr std::uint16_t kHeartbeat     = 0x0000;			// messsage count meaning
inline constexpr std::uint16_t kEndOfSession  = 0xFFFF;
inline constexpr std::uint16_t kMaxDataCount  = 0xFFFE;			// data packet capacity


// Ethernet MTU 1500 - IPv4 20 - UDP 8 = 1472 max UDP payload without any fragmentation 

inline constexpr std::size_t kMaxPacketSize   = 1400;

}	// namespace mold
