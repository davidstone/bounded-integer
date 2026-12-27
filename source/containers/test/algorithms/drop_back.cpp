// Copyright David Stone 2026.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

module;

#include <doctest/doctest.h>

#include <bounded/arithmetic/common_arithmetic.hpp>
#include <bounded/assert.hpp>

#include <operators/arrow.hpp>

export module containers.test.algorithms.drop_back;

import containers.algorithms.compare;
import containers.algorithms.drop_back;

import containers.test.test_ranges;

import containers.array;
import containers.begin_end;
import containers.common_iterator_functions;
import containers.contiguous_range;
import containers.iter_difference_t;
import containers.iterator_t;
import containers.size;
import containers.sized_range;
import containers.span;
import containers.static_vector;

import bounded;
import std_module;

namespace {

using namespace bounded::literal;

using sized_range_t = containers::static_vector<int, 4_bi>;
constexpr auto sized_range = sized_range_t({0, 1, 2});

static_assert(containers::contiguous_range<decltype(containers::drop_back_exactly(sized_range, 0_bi))>);
static_assert(containers::contiguous_range<decltype(containers::drop_back_exactly(sized_range, 1_bi))>);
static_assert(containers::contiguous_range<decltype(containers::drop_back_exactly(sized_range, 3_bi))>);

constexpr auto test_drop_back_exactly(auto get_source) {
	BOUNDED_ASSERT(containers::equal(
		containers::drop_back_exactly(get_source(), 0_bi),
		containers::array{0, 1, 2}
	));
	BOUNDED_ASSERT(containers::equal(
		containers::drop_back_exactly(get_source(), 1_bi),
		containers::array{0, 1}
	));
	BOUNDED_ASSERT(containers::equal(
		containers::drop_back_exactly(get_source(), 2_bi),
		containers::array{0}
	));
	BOUNDED_ASSERT(containers::equal(
		containers::drop_back_exactly(get_source(), 3_bi),
		containers::array<int, 0_bi>()
	));
	static_assert(!requires { containers::drop_back_exactly(get_source(), -1_bi); });
	static_assert(requires { containers::drop_back_exactly(get_source(), 4_bi); });
	static_assert(
		std::same_as<decltype(get_source()), containers::span<int const>> or
		!requires { containers::drop_back_exactly(get_source(), 5_bi); }
	);
	return true;
}

constexpr auto make_sized_input_range = [] { return sized_input_range_t(bounded::integer<0, 4>(3_bi)); };

static_assert(test_drop_back_exactly([] -> auto const & { return sized_range; }));
static_assert(containers::drop_back_exactly(sized_range, 1_bi)[0_bi] == 0);
static_assert(test_drop_back_exactly([] { return containers::span<int const>(sized_range); }));
static_assert(containers::drop_back_exactly(containers::span<int const>(sized_range), 1_bi)[0] == 0);
static_assert(test_drop_back_exactly(make_sized_input_range));
// TODO
// static_assert(containers::size(containers::drop_back_exactly(make_sized_input_range(), 2_bi)) == 1_bi);

constexpr auto too_large_count = bounded::integer<0, 4>(4_bi);
TEST_CASE("drop_back_exactly: drop_back_exactly fails with too-large count for sized range") {
	CHECK_THROWS(containers::drop_back_exactly(sized_range, too_large_count));
}
TEST_CASE("drop_back_exactly: drop_back_exactly fails with too-large count for sized input range") {
	CHECK_THROWS(containers::drop_back_exactly(make_sized_input_range(), too_large_count));
}

} // namespace