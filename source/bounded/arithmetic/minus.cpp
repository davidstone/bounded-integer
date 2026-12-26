// Copyright David Stone 2026.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

module;

#include <operators/forward.hpp>
#include <operators/returns.hpp>

export module bounded.arithmetic.minus;

import bounded.arithmetic.plus;
import bounded.arithmetic.unary_minus;
import bounded.bounded_integer;
import bounded.integer;

namespace bounded {

export constexpr auto operator-(auto && lhs, bounded_integer auto const rhs) OPERATORS_RETURNS(
	OPERATORS_FORWARD(lhs) + -rhs
)

} // namespace bounded

static_assert(bounded::constant<0> - bounded::constant<0> == bounded::constant<0>);
static_assert(bounded::constant<1> - bounded::constant<0> == bounded::constant<1>);
static_assert(bounded::constant<0> - bounded::constant<1> == bounded::constant<-1>);
static_assert(bounded::constant<1> - bounded::constant<1> == bounded::constant<0>);
