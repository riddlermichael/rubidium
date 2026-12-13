#pragma once

#include <rb/core/move.hpp>
#include <rb/core/requires.hpp>
#include <rb/core/traits/assignable.hpp>
#include <rb/core/traits/constructible.hpp>
#include <rb/core/traits/declval.hpp>
#include <rb/core/traits/ops.hpp>
#include <rb/core/types.hpp>

namespace rb::core {

namespace impl::swap {

	template <class T, class U>
	void swap(T&, U&) = delete;

	template <class T, class U, class = void>
	struct HasAdlSwap : False {};

	template <class T, class U>
	struct HasAdlSwap<T, U, Void<decltype(swap(RB_DECLVAL(T), RB_DECLVAL(U)))>> : True {};

	template <class T, class U>
	inline constexpr bool hasAdlSwap = HasAdlSwap<T, U>::value;

	template <class T>
	inline constexpr bool isMoveSwappable = isMoveConstructible<T> && isMoveAssignable<T>;

	template <class T>
	inline constexpr bool isNothrowMoveSwappable = isNothrowMoveConstructible<T> && isNothrowMoveAssignable<T>;

	struct Swap {
		template <class T, class U,
		    RB_REQUIRES(hasAdlSwap<T, U>)>
		constexpr void operator()(T&& lhs, U&& rhs) const RB_NOEXCEPT_LIKE(swap(RB_FWD(lhs), RB_FWD(rhs))) {
			swap(RB_FWD(lhs), RB_FWD(rhs));
		}

		template <class T, class U, usize n,
		    class = Void<
		        decltype(RB_DECLVAL(Swap)(RB_DECLVAL(T&), RB_DECLVAL(U&))),
		        decltype(RB_DECLVAL(Swap)(RB_DECLVAL(U&), RB_DECLVAL(T&)))
		    >,
		    RB_REQUIRES(!hasAdlSwap<T (&)[n], U (&)[n]>
		        && !hasAdlSwap<U (&)[n], T (&)[n]>)>
		constexpr void operator()(T (&lhs)[n], U (&rhs)[n]) const RB_NOEXCEPT_LIKE((*this)(lhs[0], rhs[0])) {
			for (usize pos = 0; pos < n; ++pos) {
				(*this)(lhs[pos], rhs[pos]);
			}
		}

		template <class T,
		    RB_REQUIRES(!hasAdlSwap<T&, T&> && isMoveSwappable<T>)>
		constexpr void operator()(T& lhs, T& rhs) const noexcept(isNothrowMoveSwappable<T>) {
			T tmp = RB_MOVE(lhs);
			lhs = RB_MOVE(rhs);
			rhs = RB_MOVE(tmp);
		}
	};

} // namespace impl::swap

namespace ops {

	inline constexpr impl::swap::Swap swap;

} // namespace ops

namespace impl::swap {

	template <class T, class U, class = void>
	struct IsSwappableWith : False {};

	template <class T, class U>
	struct IsSwappableWith<T, U, Void<decltype(ops::swap(RB_DECLVAL(T), RB_DECLVAL(U)))>> : True {};

	template <class T, class U, class = void>
	struct IsNothrowSwappableWith : False {};

	template <class T, class U>
	struct IsNothrowSwappableWith<T, U, Void<decltype(ops::swap(RB_DECLVAL(T), RB_DECLVAL(U)))>>
	    : Bool<noexcept(ops::swap(RB_DECLVAL(T), RB_DECLVAL(U)))> {};

} // namespace impl::swap

template <class T, class U>
using IsSwappableWith = And<
    impl::swap::IsSwappableWith<T, U>,
    impl::swap::IsSwappableWith<U, T>
>;

template <class T, class U>
inline constexpr bool isSwappableWith = IsSwappableWith<T, U>::value;

template <class T, class U>
using IsNothrowSwappableWith = And<
    impl::swap::IsNothrowSwappableWith<T, U>,
    impl::swap::IsNothrowSwappableWith<U, T>
>;

template <class T, class U>
inline constexpr bool isNothrowSwappableWith = IsNothrowSwappableWith<T, U>::value;

template <class T>
using IsSwappable = IsSwappableWith<T&, T&>;

template <class T>
inline constexpr bool isSwappable = IsSwappable<T>::value;

template <class T>
using IsNothrowSwappable = IsNothrowSwappableWith<T&, T&>;

template <class T>
inline constexpr bool isNothrowSwappable = IsNothrowSwappable<T>::value;

} // namespace rb::core
