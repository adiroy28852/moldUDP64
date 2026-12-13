#pragma once

#include <cstddef>
#include <cstdint>
#include <expected>
#include <span>

#include "mold/byte_io.hpp"
#include "mold/constants.hpp"
#include "mold/session.hpp"

namespace mold {

struct Header {
	Session session;
	std::uint64_t		seq;
	std::uint16_t		count;
};

enum class DecodeError { TooShort, TruncatedMessage, TrailingBytes };

struct PacketView {
	Header hdr;
	std::span<const std::byte> body;	// bytes after the 20-byte header

	bool is_heartbeat() const 	{ return hdr.count == kHeartbeat; }
	bool is_end_of_session() const 	{ return hdr.count == kEndOfSession; }
};

class PacketBuilder {
public:
	PacketBuilder(std::span<std::byte> buf, Session s);

	void start(std::uint64_t first_seq);				// reset : write header, count = 0
	bool try_add(std::span<const std::byte> msg);			// false if count = kMaxDataCount or it dznt fit
	std::span<const std::byte> finish();				// patch coount into header, return used bytes

	std::uint16_t		 count() const;
	bool 			 empty() const;
	std::uint64_t		 next_seq() const;			// first seq + count
};

struct Request { Session session; std::uint64_t seq; std::uint16_t count; };

// validate full packet - prefix fitting end to end and no trail garbage
// so that reading msgs is never outof bound error
std::expected<PacketView, DecodeError> decode_packet(std::span<const std::byte> pkt);

std::span<const std::byte> encode_heartbeat		(std::span<std::byte> buf, const Session&, std::uint64_t next_seq);
std::span<const std::byte> encode_end_of_session	(std::span<std::byte> buf, const Session&, std::uint64_t next_seq);

template<class F>
void for_each_message(const PacketView& p, F&& f) {
	if(p.is_heartbeat() or p.is_end_of_session()) return;
	
	auto off = 0uz;
	for(auto i = 0uz; i<p.hdr.count ; i++) {
		const auto len = load_be<std::uint16_t>(p.body.data() + off);
		off += kMsgLenField;
		f(p.hdr.seg + i, p.body.subspan(off, len));
		off += len;
	}
}

}	// namespace mold;
