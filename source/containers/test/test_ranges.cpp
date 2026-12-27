// Copyright David Stone 2026.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

module;

#include <bounded/arithmetic/common_arithmetic.hpp>
#include <bounded/assert.hpp>

#include <operators/arrow.hpp>

export module containers.test.test_ranges;

import bounded;
import numeric_traits;
import std_module;

using namespace bounded::literal;

inline namespace adl {

BOUNDED_COMMON_ARITHMETIC(export)

template<int max_size>
using count_t = bounded::integer<0, max_size>;

enum class category {
	input,
	forward,
	forward_random_access,
};

template<typename Count, category c>
using offset = std::conditional_t<
	c >= category::forward_random_access,
	Count,
	bounded::constant_t<1>
>;

template<typename Size, category c>
struct iterator {
	static constexpr auto max_size = bounded::assume_in_range<int>(numeric_traits::max_value<Size>);
	using count_type = count_t<max_size>;
	using difference_type = bounded::integer<-max_size, max_size>;

	explicit constexpr iterator(count_type const count, count_type const last):
		m_count(count),
		m_last(last)
	{
		BOUNDED_ASSERT(count <= last);
	}

	iterator(iterator &&) = default;
	iterator(iterator const &) requires(c >= category::forward) = default;
	auto operator=(iterator &&) -> iterator & = default;
	auto operator=(iterator const &) -> iterator & requires(c >= category::forward) = default;

	constexpr auto operator*() const -> count_type {
		return m_count;
	}
	OPERATORS_ARROW_DEFINITIONS

	friend constexpr auto operator+(
		iterator const lhs,
		offset<count_type, c> const rhs
	) -> iterator {
		return iterator(bounded::check_in_range<count_type>(lhs.m_count + rhs), lhs.m_last);
	}

	friend auto operator==(iterator, iterator) -> bool requires(c >= category::forward) = default;
	friend constexpr auto operator==(iterator const & lhs, std::default_sentinel_t) -> bool
		requires(c == category::input)
	{
		return lhs.m_count == lhs.m_last;
	}

private:
	[[no_unique_address]] count_type m_count;
	[[no_unique_address]] count_type m_last;
};

export template<typename Size>
struct sized_forward_random_access_range_t {
	explicit constexpr sized_forward_random_access_range_t(Size size):
		m_size(size)
	{
	}
	constexpr auto begin() const {
		return iterator<Size, category::forward_random_access>(0_bi, m_size);
	}
	constexpr auto end() const {
		return iterator<Size, category::forward_random_access>(m_size, m_size);
	}
	constexpr auto size() const -> Size {
		return m_size;
	}
private:
	[[no_unique_address]] Size m_size;
};

export template<typename Size>
struct forward_random_access_range_t {
	explicit constexpr forward_random_access_range_t(Size size):
		m_size(size)
	{
	}
	constexpr auto begin() const {
		return iterator<Size, category::forward_random_access>(0_bi, m_size);
	}
	constexpr auto end() const {
		return iterator<Size, category::forward_random_access>(m_size, m_size);
	}
private:
	[[no_unique_address]] Size m_size;
};

export template<typename Size>
struct sized_forward_range_t {
	explicit constexpr sized_forward_range_t(Size size):
		m_size(size)
	{
	}
	constexpr auto begin() const {
		return iterator<Size, category::forward>(0_bi, m_size);
	}
	constexpr auto end() const {
		return iterator<Size, category::forward>(m_size, m_size);
	}
	constexpr auto size() const -> Size {
		return m_size;
	}
private:
	[[no_unique_address]] Size m_size;
};

export template<typename Size>
struct forward_range_t {
	explicit constexpr forward_range_t(Size size):
		m_size(size)
	{
	}
	constexpr auto begin() const {
		return iterator<Size, category::forward>(0_bi, m_size);
	}
	constexpr auto end() const {
		return iterator<Size, category::forward>(m_size, m_size);
	}
private:
	[[no_unique_address]] Size m_size;
};

export template<typename Size>
struct sized_input_range_t {
	explicit constexpr sized_input_range_t(Size size):
		m_size(size)
	{
	}
	sized_input_range_t(sized_input_range_t &&) = default;
	sized_input_range_t(sized_input_range_t const &) = delete;
	auto operator=(sized_input_range_t &&) -> sized_input_range_t & = default;
	auto operator=(sized_input_range_t const &) -> sized_input_range_t & = delete;

	constexpr auto begin() && {
		return iterator<Size, category::input>(0_bi, m_size);
	}
	static constexpr auto end() {
		return std::default_sentinel;
	}
	constexpr auto size() const -> Size {
		return m_size;
	}
private:
	[[no_unique_address]] Size m_size;
};

export template<typename Size>
struct input_range_t {
	explicit constexpr input_range_t(Size size):
		m_size(size)
	{
	}
	input_range_t(input_range_t &&) = default;
	input_range_t(input_range_t const &) = delete;
	auto operator=(input_range_t &&) -> input_range_t & = default;
	auto operator=(input_range_t const &) -> input_range_t & = delete;

	constexpr auto begin() && {
		return iterator<Size, category::input>(0_bi, m_size);
	}
	static constexpr auto end() {
		return std::default_sentinel;
	}
private:
	[[no_unique_address]] Size m_size;
};

} // inline namespace adl
