// Copyright David Stone 2019.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

module;

#include <doctest/doctest.h>

#include <bounded/arithmetic/common_arithmetic.hpp>
#include <bounded/assert.hpp>

#include <operators/arrow.hpp>

export module containers.test.take;

import containers.algorithms.compare;
import containers.test.test_ranges;

import containers.array;
import containers.begin_end;
import containers.common_iterator_functions;
import containers.contiguous_range;
import containers.iter_difference_t;
import containers.iterator_t;
import containers.size;
import containers.sized_range;
import containers.take;

import bounded;
import std_module;

namespace {

using namespace bounded::literal;

using sized_range_t = containers::array<int, 8_bi>;
constexpr auto sized_range = sized_range_t{0, 1, 2, 3, 4, 5, 6, 7};

static_assert(containers::contiguous_range<decltype(containers::take(sized_range, 8_bi))>);
static_assert(containers::contiguous_range<decltype(containers::take_exactly(sized_range, 8_bi))>);
static_assert(containers::contiguous_range<decltype(containers::check_size_not_greater_than(sized_range, 8_bi))>);

constexpr auto make_sized = [] -> auto const & { return sized_range; };
constexpr auto make_sized_forward_random_access_range = [] {
	return sized_forward_random_access_range_t(8_bi);
};
constexpr auto make_forward_range = [] { return forward_range_t(8_bi); };
constexpr auto make_sized_input_range = [] { return sized_input_range_t(8_bi); };
constexpr auto make_input_range = [] { return input_range_t(8_bi); };

constexpr auto test_take(auto get_source) {
	BOUNDED_ASSERT(containers::equal(containers::take(get_source(), 8_bi), sized_range));
	BOUNDED_ASSERT(containers::equal(containers::take(get_source(), 4_bi), containers::array{0, 1, 2, 3}));
	BOUNDED_ASSERT(containers::equal(containers::take(get_source(), 1_bi), containers::array{0}));
	BOUNDED_ASSERT(containers::equal(containers::take(get_source(), 0_bi), containers::array<int, 0_bi>()));
	BOUNDED_ASSERT(containers::equal(containers::take(get_source(), 12_bi), sized_range));
	return true;
}
static_assert(test_take(make_sized));
static_assert(containers::take(sized_range, 4_bi)[3_bi] == 3);
static_assert(test_take(make_forward_range));
static_assert(test_take(make_input_range));

template<typename Range, auto index>
concept takeable = requires(Range range) { containers::take(range, index); };

static_assert(!takeable<sized_range_t, -1_bi>);
static_assert(!takeable<forward_range_t<bounded::constant_t<8>>, -1_bi>);
static_assert(!takeable<input_range_t<bounded::constant_t<8>>, -1_bi>);


constexpr auto test_take_exactly(auto get_source) {
	BOUNDED_ASSERT(containers::equal(containers::take_exactly(get_source(), 8_bi), sized_range));
	BOUNDED_ASSERT(containers::equal(
		containers::take_exactly(get_source(), 4_bi),
		containers::array{0, 1, 2, 3}
	));
	BOUNDED_ASSERT(containers::equal(
		containers::take_exactly(get_source(), bounded::integer<0, 8>(4_bi)),
		containers::array{0, 1, 2, 3}
	));
	BOUNDED_ASSERT(containers::equal(
		containers::take_exactly(get_source(), 1_bi),
		containers::array{0}
	));
	BOUNDED_ASSERT(containers::equal(
		containers::take_exactly(get_source(), 0_bi),
		containers::array<int, 0_bi>()
	));
	static_assert(containers::statically_sized_range<decltype(containers::take_exactly(get_source(), 4_bi))>);
	BOUNDED_ASSERT(containers::size(containers::take_exactly(get_source(), 4_bi)) == 4_bi);
	BOUNDED_ASSERT(containers::size(containers::take_exactly(get_source(), bounded::integer<0, 8>(4_bi))) == 4_bi);
	return true;
}
static_assert(test_take_exactly(make_sized));
static_assert(containers::take_exactly(sized_range, 4_bi)[3_bi] == 3);
static_assert(test_take_exactly(make_sized_forward_random_access_range));
static_assert(test_take_exactly(make_sized_input_range));

template<typename Range, auto index>
concept exactly_takeable = requires(Range range) { containers::take_exactly(std::move(range), index); };

static_assert(!exactly_takeable<sized_range_t, -1_bi>);
static_assert(!exactly_takeable<forward_range_t<bounded::constant_t<8>>, -1_bi>);
static_assert(!exactly_takeable<sized_input_range_t<bounded::constant_t<8>>, -1_bi>);
static_assert(!exactly_takeable<input_range_t<bounded::constant_t<8>>, -1_bi>);
static_assert(exactly_takeable<sized_range_t, 8_bi>);
static_assert(!exactly_takeable<forward_range_t<bounded::constant_t<8>>, 8_bi>);
static_assert(exactly_takeable<sized_input_range_t<bounded::constant_t<8>>, 8_bi>);
static_assert(!exactly_takeable<input_range_t<bounded::constant_t<8>>, 8_bi>);
static_assert(!exactly_takeable<sized_range_t, 9_bi>);
static_assert(!exactly_takeable<forward_range_t<bounded::constant_t<8>>, 9_bi>);
static_assert(!exactly_takeable<sized_input_range_t<bounded::constant_t<8>>, 9_bi>);
static_assert(!exactly_takeable<input_range_t<bounded::constant_t<8>>, 9_bi>);
static_assert(!exactly_takeable<input_range_t<bounded::constant_t<8>>, bounded::integer<0, 9>(8_bi)>);

constexpr auto too_large_count = bounded::integer<0, 8>(8_bi);
TEST_CASE("take_exactly: take_exactly throws with too-large count for sized forward random access range") {
	CHECK_THROWS(containers::take_exactly(
		sized_forward_random_access_range_t(bounded::integer<0, 8>(4_bi)),
		8_bi
	));
}
TEST_CASE("take_exactly: take_exactly throws with too-large count for sized input range") {
	CHECK_THROWS(containers::take_exactly(
		sized_input_range_t(bounded::integer<0, 8>(4_bi)),
		too_large_count
	));
}


constexpr auto test_check_size_not_greater_than(auto get_source) {
	BOUNDED_ASSERT(containers::equal(
		containers::check_size_not_greater_than(get_source(), 8_bi),
		sized_range
	));
	BOUNDED_ASSERT(containers::equal(
		containers::check_size_not_greater_than(get_source(), 12_bi),
		sized_range
	));
	return true;
}
static_assert(test_check_size_not_greater_than([] -> auto const & { return sized_range; }));
static_assert(containers::check_size_not_greater_than(sized_range, 8_bi)[3_bi] == 3);
static_assert(test_check_size_not_greater_than(make_forward_range));
static_assert(test_check_size_not_greater_than(make_input_range));

template<typename Range, auto index>
concept check_sizable = requires(Range range) { containers::check_size_not_greater_than(std::move(range), index); };

static_assert(!check_sizable<sized_range_t, -1_bi>);
static_assert(!check_sizable<forward_range_t<bounded::constant_t<8>>, -1_bi>);
static_assert(!check_sizable<input_range_t<bounded::constant_t<8>>, -1_bi>);
static_assert(!check_sizable<sized_range_t, 1_bi>);
static_assert(check_sizable<forward_range_t<bounded::constant_t<8>>, 1_bi>);
static_assert(check_sizable<input_range_t<bounded::constant_t<8>>, 1_bi>);

TEST_CASE("check_size_not_greater_than: check_size_not_greater_than fails with count of 0 for sized range") {
	constexpr auto count = bounded::integer<0, 8>(0_bi);
	CHECK_THROWS(containers::check_size_not_greater_than(sized_range, count));
}
TEST_CASE("check_size_not_greater_than: check_size_not_greater_than fails with count of 1 for sized range") {
	constexpr auto count = bounded::integer<0, 8>(1_bi);
	CHECK_THROWS(containers::check_size_not_greater_than(sized_range, count));
}

TEST_CASE("check_size_not_greater_than: check_size_not_greater_than fails with count of 0 for unsized range") {
	CHECK_THROWS([] {
		for (auto const & _ : containers::check_size_not_greater_than(forward_range_t(8_bi), 0_bi)) {
		}
	}());
}
TEST_CASE("check_size_not_greater_than: check_size_not_greater_than fails with count of 1 for unsized range") {
	CHECK_THROWS([] {
		for (auto const & _ : containers::check_size_not_greater_than(forward_range_t(8_bi), 1_bi)) {
		}
	}());
}

TEST_CASE("check_size_not_greater_than: check_size_not_greater_than fails with count of 0 for input range") {
	CHECK_THROWS([] {
		auto range = containers::check_size_not_greater_than(input_range_t(8_bi), 0_bi);
		auto const last = containers::end(range);
		for (auto it = containers::begin(std::move(range)); it != last; ++it) {
		}
	}());
}
TEST_CASE("check_size_not_greater_than: check_size_not_greater_than fails with count of 1 for input range") {
	CHECK_THROWS([] {
		auto range = containers::check_size_not_greater_than(input_range_t(8_bi), 1_bi);
		auto const last = containers::end(range);
		for (auto it = containers::begin(std::move(range)); it != last; ++it) {
		}
	}());
}

} // namespace
