// Copyright David Stone 2023.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

module;

#include <doctest/doctest.h>

#include <bounded/assert.hpp>

export module containers.test.algorithms.zip;

import containers.algorithms.compare;
import containers.algorithms.zip;

import containers.test.test_ranges;

import containers.array;
import containers.common_iterator_functions;
import containers.is_empty;
import containers.iterator;
import containers.iterator_t;
import containers.subrange;

import bounded;
import tv;

using containers::operator+;
using containers::operator+=;
using containers::operator-=;
using containers::operator++;
using containers::operator--;

using namespace bounded::literal;

static_assert(containers::iterator<containers::iterator_t<decltype(containers::zip())>>);
static_assert(containers::iterator<containers::iterator_t<decltype(containers::zip_smallest())>>);

static_assert(containers::is_empty(containers::zip()));
static_assert(containers::is_empty(containers::zip_smallest()));

constexpr auto a1 = containers::array({1, 2});
constexpr auto a2 = containers::array({3, 4});
constexpr auto a3 = containers::array({3, 4, 5});
constexpr auto expected = containers::array({tv::tuple(1, 3), tv::tuple(2, 4)});
static_assert(containers::equal(containers::zip(a1), a1));
static_assert(containers::equal(containers::zip_smallest(a1), a1));
static_assert(containers::equal(containers::zip(a1, a2), expected));
static_assert(containers::equal(containers::zip_smallest(a1, a2), expected));
static_assert(containers::equal(containers::zip_smallest(a1, a3), expected));

constexpr auto make = [](auto const size) { return input_range_t(bounded::integer<0, 3>(size)); };
template<int max>
using count = bounded::integer<0, max>;

static_assert(containers::is_empty(containers::zip(make(0_bi))));
static_assert(containers::is_empty(containers::zip_smallest(make(0_bi))));
static_assert(containers::equal(
	containers::zip(make(1_bi)),
	containers::array({tv::tuple(0_bi)})
));
static_assert(containers::equal(
	containers::zip_smallest(make(1_bi)),
	containers::array({tv::tuple(0_bi)})
));
static_assert(containers::equal(
	containers::zip(make(1_bi), make(1_bi)),
	containers::array({tv::tuple(0_bi, 0_bi)})
));
static_assert(containers::equal(
	containers::zip_smallest(make(1_bi), make(1_bi)),
	containers::array({tv::tuple(0_bi, 0_bi)})
));
static_assert(containers::equal(
	containers::zip(make(2_bi), a2),
	containers::array({tv::tuple(count<1>(0_bi), 3), tv::tuple(count<1>(1_bi), 4)})
));
static_assert(containers::equal(
	containers::zip_smallest(make(2_bi), a2),
	containers::array({tv::tuple(count<1>(0_bi), 3), tv::tuple(count<1>(1_bi), 4)})
));

static_assert(containers::equal(
	containers::zip_smallest(make(3_bi), a2),
	containers::array({tv::tuple(count<2>(0_bi), 3), tv::tuple(count<2>(1_bi), 4)})
));

static_assert(containers::equal(
	containers::zip(make(2_bi), sized_input_range_t(bounded::integer<0, 4>(2_bi)), a1),
	containers::array({
		tv::tuple(count<2>(0_bi), count<4>(0_bi), 1),
		tv::tuple(count<2>(1_bi), count<4>(1_bi), 2),
	})
));
static_assert(containers::equal(
	containers::zip_smallest(make(2_bi), sized_input_range_t(bounded::integer<0, 4>(2_bi)), a1),
	containers::array({
		tv::tuple(count<2>(0_bi), count<4>(0_bi), 1),
		tv::tuple(count<2>(1_bi), count<4>(1_bi), 2),
	})
));

TEST_CASE("zip: unequal-sized zips throws with sized inputs") {
	// TODO: This should not compile because it's statically sized
	CHECK_THROWS(containers::zip(
		containers::array<int, 0_bi>(),
		containers::array<int, 1_bi>()
	));
}
TEST_CASE("zip: unequal-sized zips throws with unsized inputs") {
	auto zipped = containers::zip(
		make(0_bi),
		make(1_bi)
	);
	CHECK_THROWS(static_cast<void>(std::move(zipped).begin() != std::move(zipped).end()));
}
TEST_CASE("zip: unequal-sized zips throws with some sized some unsized inputs") {
	auto zipped = containers::zip(
		containers::array<int, 0_bi>(),
		make(1_bi)
	);
	CHECK_THROWS(static_cast<void>(std::move(zipped).begin() != std::move(zipped).end()));
}