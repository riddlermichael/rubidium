#pragma once

#include <rb/core/Version.hpp>

namespace rb::core {

class CompilerInfo final {
public:
	enum class RB_OPEN_ENUM Id {
		kClang = 0,
		kGcc = 1,
		kMingw = 2,
		kMsvc = 3,
	};

#if defined(RB_COMPILER_CLANG)
	static constexpr auto kThisId = Id::kClang;
#elif defined(RB_COMPILER_GCC)
	static constexpr auto kThisId = Id::kGcc;
#elif defined(RB_COMPILER_MINGW)
	static constexpr auto kThisId = Id::kMingw;
#elif defined(RB_COMPILER_MSVC)
	static constexpr auto kThisId = Id::kMsvc;
#endif

	static constexpr Version kThisVersion{
	    RB_COMPILER_VERSION_MAJOR,
	    RB_COMPILER_VERSION_MINOR,
	    RB_COMPILER_VERSION_PATCH,
	};

	static CompilerInfo const kThis;

	// ReSharper disable once CppDFAConstantParameter
	constexpr CompilerInfo(Id id, Version version, czstring desc = nullptr) noexcept
	    : id_{id}
	    , version_{version}
	    , desc_{desc} {
	}

	constexpr Id id() const noexcept {
		return id_;
	}

	constexpr Version version() const noexcept {
		return version_;
	}

	constexpr czstring desc() const noexcept {
		return desc_;
	}

private:
	Id id_;
	Version version_;
	czstring desc_;
};

constexpr CompilerInfo CompilerInfo::kThis{kThisId, kThisVersion
// there is no string description for MSVC compilers except a string version
#ifndef RB_COMPILER_MSVC
    ,
    RB_COMPILER_VERSION_STRING
#endif
};

inline std::ostream& operator<<(std::ostream& os, CompilerInfo::Id id) {
	using Id = CompilerInfo::Id;
	switch (id) {
		case Id::kClang: return os << "Clang";
		case Id::kGcc  : return os << "GCC";
		case Id::kMingw: return os << "MinGW";
		case Id::kMsvc : return os << "MSVC";
		default        : return os << "C++ compiler";
	}
}

inline std::ostream& operator<<(std::ostream& os, CompilerInfo const& compiler) {
	os << compiler.id() << ' ';
	return compiler.desc()
	    ? os << compiler.desc()
	    : os << compiler.version();
}

} // namespace rb::core
