// Copyright David Stone 2026.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

export module bounded.constant_integer;

import bounded.integer;

namespace bounded {

template<typename>
constexpr auto is_constant = false;

template<auto value>
constexpr auto is_constant<constant_t<value>> = true;

export template<typename T>
concept constant_integer = is_constant<T>;

} // namespace bounded
