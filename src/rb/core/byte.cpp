#include "byte.hpp"

#include <ostream>

std::ostream& rb::core::operator<<(std::ostream& os, byte value) {
	static constexpr char kHexDigits[] = "0123456789abcdef";
	auto const v = static_cast<unsigned char>(value);
	char const buffer[4] = {'0', 'x', kHexDigits[v >> 4], kHexDigits[v & 0x0F]}; // NOLINT(*-pro-bounds-constant-array-index)
	os.write(buffer, 4); // NOLINT(*-pro-bounds-array-to-pointer-decay)
	return os;
}
