#pragma once

#include <initializer_list>

#include <rb/core/helpers.hpp>
#include <rb/core/requires.hpp>
#include <rb/core/traits/CommonType.hpp>
#include <rb/core/traits/detection.hpp>
#include <rb/core/traits/Signed.hpp>

namespace rb::core {

namespace impl::iter {

	RB_METHOD_DETECTOR_NAME(begin, BeginMember)
	RB_METHOD_DETECTOR_NAME(end, EndMember)
	RB_METHOD_DETECTOR_NAME(empty, EmptyMember)
	RB_METHOD_DETECTOR_NAME(data, DataMember)
	RB_METHOD_DETECTOR_NAME(size, SizeMember)

	template <class T>
	void begin(T&) = delete;

	template <class T>
	void end(T&) = delete;

	template <class T>
	void empty(T const&) = delete;

	template <class T>
	void data(T&) = delete;

	template <class T>
	void size(T const&) = delete;

	RB_FUNCTION_DETECTOR(begin, AdlBegin)
	RB_FUNCTION_DETECTOR(end, AdlEnd)
	RB_FUNCTION_DETECTOR(empty, AdlEmpty)
	RB_FUNCTION_DETECTOR(data, AdlData)
	RB_FUNCTION_DETECTOR(size, AdlSize)

	struct Begin {
		template <class T, usize n>
		[[nodiscard]] constexpr T* operator()(T (&a)[n]) const noexcept {
			return a;
		}

		template <class C,
		    RB_REQUIRES(HasBeginMember<C&>::value)>
		[[nodiscard]] constexpr decltype(auto) operator()(C& c) const RB_NOEXCEPT_LIKE(c.begin()) {
			return c.begin();
		}

		template <class C,
		    RB_REQUIRES(!HasBeginMember<C&>::value && HasAdlBegin<C&>::value)>
		[[nodiscard]] constexpr decltype(auto) operator()(C& c) const RB_NOEXCEPT_LIKE(begin(c)) {
			return begin(c);
		}
	};

	struct End {
		template <class T, usize n>
		[[nodiscard]] constexpr T* operator()(T (&a)[n]) const noexcept {
			return a + n;
		}

		template <class C,
		    RB_REQUIRES(HasEndMember<C&>::value)>
		[[nodiscard]] constexpr decltype(auto) operator()(C& c) const RB_NOEXCEPT_LIKE(c.end()) {
			return c.end();
		}

		template <class C,
		    RB_REQUIRES(!HasEndMember<C&>::value && HasAdlEnd<C&>::value)>
		[[nodiscard]] constexpr decltype(auto) operator()(C& c) const RB_NOEXCEPT_LIKE(end(c)) {
			return end(c);
		}
	};

	RB_FUNCTION_DETECTOR(Begin{}, BeginCall)
	RB_FUNCTION_DETECTOR(End{}, EndCall)

	struct CBegin {
		template <class C,
		    RB_REQUIRES_T(HasBeginCall<C const&>)>
		[[nodiscard]] constexpr decltype(auto) operator()(C const& c) const RB_NOEXCEPT_LIKE(Begin{}(c)) {
			return Begin{}(c);
		}
	};

	struct CEnd {
		template <class C,
		    RB_REQUIRES_T(HasEndCall<C const&>)>
		[[nodiscard]] constexpr decltype(auto) operator()(C const& c) const RB_NOEXCEPT_LIKE(End{}(c)) {
			return End{}(c);
		}
	};

	struct Empty {
		template <class T, usize n>
		[[nodiscard]] constexpr bool operator()(T const (&a)[n]) const noexcept {
			RB_UNUSED(a);
			return false;
		}

		template <class E>
		[[nodiscard]] constexpr bool operator()(std::initializer_list<E> il) const noexcept {
			return il.size() == 0;
		}

		template <class C,
		    RB_REQUIRES(HasEmptyMember<C const&>::value)>
		[[nodiscard]] constexpr decltype(auto) operator()(C const& c) const RB_NOEXCEPT_LIKE(c.empty()) {
			return c.empty();
		}

		template <class C,
		    RB_REQUIRES(!HasEmptyMember<C const&>::value && HasAdlEmpty<C const&>::value)>
		[[nodiscard]] constexpr decltype(auto) operator()(C const& c) const RB_NOEXCEPT_LIKE(empty(c)) {
			return empty(c);
		}
	};

	struct Data {
		template <class T, usize n>
		[[nodiscard]] constexpr T* operator()(T (&a)[n]) const noexcept {
			return a;
		}

		template <class T>
		[[nodiscard]] constexpr T const* operator()(std::initializer_list<T> il) const noexcept {
			return il.begin();
		}

		template <class C,
		    RB_REQUIRES(HasDataMember<C&>::value)>
		[[nodiscard]] constexpr decltype(auto) operator()(C& c) const RB_NOEXCEPT_LIKE(c.data()) {
			return c.data();
		}

		template <class C,
		    RB_REQUIRES(!HasDataMember<C&>::value && HasAdlData<C&>::value)>
		[[nodiscard]] constexpr decltype(auto) operator()(C& c) const RB_NOEXCEPT_LIKE(data(c)) {
			return data(c);
		}
	};

	struct Size {
		template <class T, usize n>
		[[nodiscard]] constexpr usize operator()(T const (&a)[n]) const noexcept {
			RB_UNUSED(a);
			return n;
		}

		template <class C,
		    RB_REQUIRES(HasSizeMember<C const&>::value)>
		[[nodiscard]] constexpr decltype(auto) operator()(C const& c) const RB_NOEXCEPT_LIKE(c.size()) {
			return c.size();
		}

		template <class C,
		    RB_REQUIRES(!HasSizeMember<C const&>::value && HasAdlSize<C const&>::value)>
		[[nodiscard]] constexpr decltype(auto) operator()(C const& c) const RB_NOEXCEPT_LIKE(size(c)) {
			return size(c);
		}
	};

	RB_FUNCTION_DETECTOR(Size{}, SizeCall)

	struct SSize {
		template <class C,
		    RB_REQUIRES_T(HasSizeCall<C const&>)>
		[[nodiscard]] constexpr decltype(auto) operator()(C const& c) const RB_NOEXCEPT_LIKE(Size{}(c)) {
			auto const sz = Size{}(c);
			using R = CommonType<isize, SignedType<decltype(sz)>>;
			return static_cast<R>(sz);
		}
	};

} // namespace impl::iter

namespace ops {

	inline constexpr impl::iter::Begin begin;
	inline constexpr impl::iter::End end;
	inline constexpr impl::iter::CBegin cbegin;
	inline constexpr impl::iter::CEnd cend;
	inline constexpr impl::iter::Empty empty;
	inline constexpr impl::iter::Data data;
	inline constexpr impl::iter::Size size;
	inline constexpr impl::iter::SSize ssize;

} // namespace ops

RB_FUNCTION_DETECTOR(ops::begin, Begin)
RB_FUNCTION_DETECTOR(ops::end, End)
RB_FUNCTION_DETECTOR(ops::cbegin, CBegin)
RB_FUNCTION_DETECTOR(ops::cend, CEnd)
RB_FUNCTION_DETECTOR(ops::empty, Empty)
RB_FUNCTION_DETECTOR(ops::data, Data)
RB_FUNCTION_DETECTOR(ops::size, Size)
RB_FUNCTION_DETECTOR(ops::ssize, SSize)

} // namespace rb::core
