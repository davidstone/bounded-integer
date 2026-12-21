// Copyright David Stone 2026.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

export module containers.indirect_bit_cast;

import bounded.constant_integer;
import containers.range_value_t;
import containers.span;
import containers.to_array;

import bounded;
import std_module;

using namespace bounded::literal;

namespace containers {

template<typename T>
concept trivially_copyable = std::is_trivially_copyable_v<T>;

template<typename Target, typename Source>
constexpr auto is_compatible_span = false;

template<typename Target, trivially_copyable Value, bounded::constant_integer Size>
constexpr auto is_compatible_span<Target, span<Value, Size>> =
	sizeof(Target) == bounded::size_of<Value> * Size();

template<typename Source, typename Target>
concept byte_view_for = is_compatible_span<Target, Source>;

export template<trivially_copyable T>
constexpr auto indirect_bit_cast(byte_view_for<T> auto const source) -> T {
	auto const bytes = ::containers::to_array(source);
	return std::bit_cast<T>(bytes);
}

} // namespace containers
