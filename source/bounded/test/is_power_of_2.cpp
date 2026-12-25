// Copyright David Stone 2026.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

module;

#include <numeric_traits/has_int128.hpp>

export module bounded.test.is_power_of_2;

import bounded.arithmetic.left_shift;
import bounded.arithmetic.unary_minus;
import bounded.integer;
import bounded.literal;
import bounded.is_power_of_2;

import numeric_traits;

using namespace bounded::literal;

static_assert(!bounded::is_power_of_2(-1_bi));
static_assert(!bounded::is_power_of_2(0_bi));
static_assert(bounded::is_power_of_2(1_bi));
static_assert(bounded::is_power_of_2(2_bi));
static_assert(!bounded::is_power_of_2(3_bi));
static_assert(bounded::is_power_of_2(1_bi << 63_bi));
#ifdef NUMERIC_TRAITS_HAS_INT128
static_assert(bounded::is_power_of_2(1_bi << 127_bi));
#endif