// Copyright David Stone 2026.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

export module containers.test.indirect_bit_cast;

import containers.indirect_bit_cast;
import containers.span;

import bounded;
import std_module;

using namespace bounded::literal;

constexpr auto x = 5U;
static_assert(containers::indirect_bit_cast<int>(containers::span(std::addressof(x), 1_bi)) == 5);
