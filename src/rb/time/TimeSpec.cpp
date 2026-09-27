#include "TimeSpec.hpp"

#include <ostream>

std::ostream& rb::time::operator<<(std::ostream& os, TimeSpec ts) {
	return os << "TimeSpec{secs: " << ts.seconds() << ", nsecs: " << ts.nanoseconds() << "}";
}
