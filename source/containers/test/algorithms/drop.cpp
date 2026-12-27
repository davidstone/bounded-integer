// Copyright David Stone 2019.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

module;

#include <doctest/doctest.h>

#include <bounded/arithmetic/common_arithmetic.hpp>
#include <bounded/assert.hpp>

#include <operators/arrow.hpp>

export module containers.test.algorithms.drop;

import containers.algorithms.compare;
import containers.algorithms.drop;

import containers.test.test_ranges;

import containers.array;
import containers.begin_end;
import containers.common_iterator_functions;
import containers.contiguous_range;
import containers.iter_difference_t;
import containers.iterator_t;
import containers.range_size_t;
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

static_assert(containers::contiguous_range<decltype(containers::drop(sized_range, 0_bi))>);
static_assert(containers::contiguous_range<decltype(containers::drop_exactly(sized_range, 0_bi))>);

constexpr auto make_forward_range = [] { return forward_range_t(bounded::integer<0, 4>(3_bi)); };
constexpr auto make_sized_input_range = [] { return sized_input_range_t(bounded::integer<0, 4>(3_bi)); };
constexpr auto make_input_range = [] { return input_range_t(bounded::integer<0, 4>(3_bi)); };

constexpr auto test_drop(auto get_source) {
	BOUNDED_ASSERT(containers::equal(containers::drop(get_source(), 0_bi), containers::array{0, 1, 2}));
	BOUNDED_ASSERT(containers::equal(containers::drop(get_source(), 1_bi), containers::array{1, 2}));
	BOUNDED_ASSERT(containers::equal(containers::drop(get_source(), 2_bi), containers::array{2}));
	BOUNDED_ASSERT(containers::equal(containers::drop(get_source(), 3_bi), containers::array<int, 0_bi>()));
	BOUNDED_ASSERT(containers::equal(containers::drop(get_source(), 4_bi), containers::array<int, 0_bi>()));
	BOUNDED_ASSERT(containers::equal(containers::drop(get_source(), 5_bi), containers::array<int, 0_bi>()));
	return true;
}
static_assert(test_drop([] -> auto const & { return sized_range; }));
static_assert(containers::drop(sized_range, 1_bi)[0_bi] == 1);
static_assert(test_drop([] { return containers::span<int const>(sized_range); }));
static_assert(containers::drop(containers::span<int const>(sized_range), 1_bi)[0] == 1);
static_assert(test_drop(make_forward_range));
static_assert(test_drop(make_sized_input_range));
static_assert(containers::size(containers::drop(make_sized_input_range(), 2_bi)) == 1_bi);
static_assert(test_drop(make_input_range));

template<typename Range, auto index>
concept droppable = requires(Range range) { containers::drop(range, index); };

static_assert(!droppable<sized_range_t, -1_bi>);
static_assert(!droppable<forward_range_t<bounded::integer<0, 4>>, -1_bi>);
static_assert(!droppable<sized_input_range_t<bounded::integer<0, 4>>, -1_bi>);
static_assert(!droppable<input_range_t<bounded::integer<0, 4>>, -1_bi>);


constexpr auto test_drop_exactly(auto get_source) {
	BOUNDED_ASSERT(containers::equal(
		containers::drop_exactly(get_source(), 0_bi),
		containers::array{0, 1, 2}
	));
	BOUNDED_ASSERT(containers::equal(
		containers::drop_exactly(get_source(), 1_bi),
		containers::array{1, 2}
	));
	BOUNDED_ASSERT(containers::equal(
		containers::drop_exactly(get_source(), 2_bi),
		containers::array{2}
	));
	BOUNDED_ASSERT(containers::equal(
		containers::drop_exactly(get_source(), 3_bi),
		containers::array<int, 0_bi>()
	));
	static_assert(!requires { containers::drop_exactly(get_source(), -1_bi); });
	static_assert(requires { containers::drop_exactly(get_source(), 4_bi); });
	static_assert(
		std::same_as<decltype(get_source()), containers::span<int const>> or
		!requires { containers::drop_exactly(get_source(), 5_bi); }
	);
	return true;
}

static_assert(test_drop_exactly([] -> auto const & { return sized_range; }));
static_assert(containers::drop_exactly(sized_range, 1_bi)[0_bi] == 1);
static_assert(test_drop_exactly([] { return containers::span<int const>(sized_range); }));
static_assert(containers::drop_exactly(containers::span<int const>(sized_range), 1_bi)[0] == 1);
static_assert(test_drop_exactly(make_forward_range));
static_assert(test_drop_exactly(make_sized_input_range));
static_assert(containers::size(containers::drop_exactly(make_sized_input_range(), 2_bi)) == 1_bi);
static_assert(test_drop_exactly(make_input_range));

constexpr auto too_large_count = bounded::integer<0, 4>(4_bi);
TEST_CASE("drop_exactly: drop_exactly fails with too-large count for sized range") {
	CHECK_THROWS(containers::drop_exactly(sized_range, too_large_count));
}
TEST_CASE("drop_exactly: drop_exactly fails with too-large count for unsized range") {
	CHECK_THROWS(containers::drop_exactly(make_forward_range(), too_large_count));
}
TEST_CASE("drop_exactly: drop_exactly fails with too-large count for sized input range") {
	CHECK_THROWS(containers::drop_exactly(make_sized_input_range(), too_large_count));
}
TEST_CASE("drop_exactly: drop_exactly fails with too-large count for unsized input range") {
	CHECK_THROWS(containers::drop_exactly(make_input_range(), too_large_count));
}

} // namespace