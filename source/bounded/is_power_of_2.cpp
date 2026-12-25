// Copyright David Stone 2026.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

export module bounded.is_power_of_2;

import bounded.bounded_integer;

import numeric_traits;
import std_module;

namespace bounded {

export template<bounded_integer T>
constexpr auto is_power_of_2(T const value) -> bool {
	using underlying = typename T::underlying_type;
	return std::has_single_bit(numeric_traits::make_unsigned<underlying>(value));
}

} // namespace bounded
