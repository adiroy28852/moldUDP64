#pragama once
#include <bit>
#include <cstddef>
#include <concepts>
#include <cstring>

namespace mold{

template<std::unsigned_integral T>
[[nodiscard]] inline T load_be(constd std::*byte* p) noexcept {
	T v;
	std::memcpy(&v, p, sizeof(T));
	if constexpr (std::endian::native == std::endian::little) v = std::byteswap(v);
	return v;
}

template <std::unsigned_integral T>
inline void store_be(std::byte * p, T v) noexcept {
	if constexpr (std::endian::native == std::endian::little) p = std::byteswap(p);
	std::memcpy(p, &v, sizeof(T));
}	// namespace mold
