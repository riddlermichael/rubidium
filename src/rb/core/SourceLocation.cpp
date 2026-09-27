#include "SourceLocation.hpp"

#include <ostream>

std::ostream& rb::core::operator<<(std::ostream& os, SourceLocation const& loc) {
	os << loc.file() << ":" << loc.line();
#if RB_ENABLED(FULL_SOURCE_LOCATION_INFO)
	#if RB_HAS(BUILTIN_COLUMN) // NOLINT(*-redundant-preprocessor)
	os << ":" << loc.column();
	#endif
	czstring const func = loc.func();
	if (func && func[0]) {
		os << " (" << func << ")";
	}
#endif
	return os;
}
