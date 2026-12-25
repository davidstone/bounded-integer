// Copyright David Stone 2026.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

export module bounded.assume_range;

import bounded.comparison;
import bounded.integer;
import bounded.normalize;
import bounded.safe_extreme;
import bounded.unchecked;

import std_module;

namespace bounded {

export template<auto lhs_min, auto lhs_max, auto rhs_min, auto rhs_max>
constexpr auto assume_greater_equal(
	integer<lhs_min, lhs_max> const value,
	integer<rhs_min, rhs_max> const other
) {
	if (value < other) {
		std::unreachable();
	}
	using result_t = bounded::integer<
		bounded::normalize<safe_max(lhs_min, rhs_min)>,
		lhs_max
	>;
	return result_t(value, bounded::unchecked);
}

export template<auto lhs_min, auto lhs_max, auto rhs_min, auto rhs_max>
constexpr auto assume_less_equal(
	integer<lhs_min, lhs_max> const value,
	integer<rhs_min, rhs_max> const other
) {
	if (value > other) {
		std::unreachable();
	}
	using result_t = bounded::integer<
		lhs_min,
		bounded::normalize<safe_min(lhs_max, rhs_max)>
	>;
	return result_t(value, bounded::unchecked);
}

export template<auto minimum, auto maximum>
constexpr auto assume_non_negative(integer<minimum, maximum> const value) {
	return ::bounded::assume_greater_equal(value, constant<0>);
}

export template<auto minimum, auto maximum>
constexpr auto assume_positive(integer<minimum, maximum> const value) {
	return ::bounded::assume_greater_equal(value, constant<1>);
}

} // namespace bounded

static_assert(assume_greater_equal(bounded::constant<1>, bounded::constant<0>) == bounded::constant<1>);
static_assert(assume_greater_equal(bounded::constant<1>, bounded::constant<1>) == bounded::constant<1>);
static_assert(assume_less_equal(bounded::constant<1>, bounded::constant<1>) == bounded::constant<1>);
static_assert(assume_less_equal(bounded::constant<0>, bounded::constant<1>) == bounded::constant<0>);
static_assert(assume_non_negative(bounded::constant<1>) == bounded::constant<1>);
static_assert(assume_positive(bounded::constant<1>) == bounded::constant<1>);
