// Copyright David Stone 2018.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

module;

#include <bounded/assert.hpp>

#include <operators/arrow.hpp>
#include <operators/bracket.hpp>
#include <operators/forward.hpp>

export module containers.algorithms.concatenate_view;

import containers.algorithms.advance;
import containers.begin_end;
import containers.common_iterator_functions;
import containers.forward_random_access_range;
import containers.forward_range;
import containers.front;
import containers.is_empty;
import containers.iter_difference_t;
import containers.iterator_t;
import containers.range_reference_t;
import containers.size;
import containers.sized_range;
import containers.subrange;
import containers.subtractable;

import bounded;
import numeric_traits;
import tv;
import std_module;

using namespace bounded::literal;

namespace containers {

template<typename LHS, typename RHS>
constexpr auto compare_sentinels(LHS const & lhs, RHS const & rhs) -> bool {
	if constexpr (bounded::equality_comparable<LHS, RHS>) {
		return lhs == rhs;
	} else {
		return true;
	}
}

template<typename LHS, typename RHS>
constexpr auto have_same_ends(LHS const & lhs, RHS const & rhs) -> bool {
	auto const & [...lhs_ranges] = lhs;
	auto const & [...rhs_ranges] = rhs;
	return (... and compare_sentinels(containers::end(lhs_ranges), containers::end(rhs_ranges)));
}

template<typename Category, typename RangeView>
concept one_is_category = std::same_as<typename iterator_t<RangeView>::iterator_category, Category>;

template<typename Category, typename... RangeViews>
inline constexpr bool any_is_category = (
	... or
	one_is_category<Category, RangeViews>
);

template<typename... RangeViews>
inline constexpr bool any_is_input_iterator = any_is_category<std::input_iterator_tag, RangeViews...>;

template<typename... RangeViews>
inline constexpr bool any_is_output_iterator = any_is_category<std::output_iterator_tag, RangeViews...>;


// This is an interesting iterator type. If the iterators of the underlying
// ranges support it, concatenate_view_iterator can efficiently support
// subtracting two iterators in constant time and random forward access. They
// cannot, however, support moving an iterator backward. Doing so would require
// either storing more state (the original begin and end and the current
// position in that range, which is one extra iterator) or require storing an
// iterator + reference (which would mean that more operations would require
// dereferencing). This puts us in the strange place where
// `it + offset - it == offset` holds, but `it + offset - offset == it` cannot
// be computed.
template<typename... RangeViews>
struct concatenate_view_iterator {
	static_assert((... and is_range_view<RangeViews>));
	static_assert(
		!any_is_input_iterator<RangeViews...> or !any_is_output_iterator<RangeViews...>,
		"Cannot combine input and output ranges in concatenate_view"
	);

	using difference_type = decltype((0_bi + ... + bounded::integer(bounded::declval<iter_difference_t<iterator_t<RangeViews>>>())));
	
	using iterator_category =
		std::conditional_t<any_is_output_iterator<RangeViews...>, std::output_iterator_tag,
		std::conditional_t<any_is_input_iterator<RangeViews...>, std::input_iterator_tag,
		std::forward_iterator_tag
	>>;
	
	using reference = bounded::common_type_and_value_category<
		range_reference_t<RangeViews>...
	>;

	concatenate_view_iterator() = default;
	constexpr explicit concatenate_view_iterator(RangeViews... range_views):
		m_range_views(std::move(range_views)...)
	{
	}


	constexpr decltype(auto) operator*() const {
		// TODO: Implement with an expansion statement `for...`
		return operator_star(0_bi);
	}
	OPERATORS_ARROW_DEFINITIONS

	template<typename Offset> requires(
		std::same_as<Offset, bounded::constant_t<1>> or
		(
			bounded::convertible_to<Offset, difference_type> and
			numeric_traits::min_value<Offset> >= 0_bi and
			(... and forward_random_access_range<RangeViews>)
		)
	)
	friend constexpr auto operator+(concatenate_view_iterator lhs, Offset const offset) -> concatenate_view_iterator {
		BOUNDED_ASSERT(offset >= 0_bi);
		using remaining_offset_t = bounded::integer<0, bounded::builtin_max_value<Offset>>;
		auto remaining_offset = remaining_offset_t(::bounded::assume_in_range<remaining_offset_t>(offset));
		auto specific_range = [&](auto const index) {
			auto range = std::move(lhs).m_range_views[index];
			if constexpr (std::same_as<Offset, bounded::constant_t<1>>) {
				if (remaining_offset == 0_bi or containers::is_empty(range)) {
					return range;
				}
				remaining_offset = 0_bi;
				return subrange(
					containers::next(containers::begin(std::move(range))),
					containers::end(std::move(range))
				);
			} else {
				auto const added_size = bounded::min(containers::size(range), remaining_offset);
				remaining_offset -= added_size;
				return subrange(
					containers::begin(std::move(range)) + added_size,
					containers::end(std::move(range))
				);
			}
		};
		auto [...indexes] = bounded::index_sequence_struct<sizeof...(RangeViews)>();
		// Use {} to enforce initialization order
		return concatenate_view_iterator{specific_range(indexes)...};
	}

	friend constexpr auto operator-(
		concatenate_view_iterator const lhs,
		concatenate_view_iterator const rhs
	) requires(... and subtractable<iterator_t<RangeViews>>) {
		BOUNDED_ASSERT(::containers::have_same_ends(lhs.m_range_views, rhs.m_range_views));

		auto const [...lhs_ranges] = lhs.m_range_views;
		auto const [...rhs_ranges] = rhs.m_range_views;
		return (... + bounded::integer(containers::begin(lhs_ranges) - containers::begin(rhs_ranges)));
	}


	friend constexpr auto operator-(
		std::default_sentinel_t,
		concatenate_view_iterator const rhs
	) requires(... and sized_range<RangeViews>) {
		auto const [...ranges] = rhs.m_range_views;
		return (... + containers::size(ranges));
	}

	friend constexpr auto operator-(concatenate_view_iterator const lhs, std::default_sentinel_t const rhs) {
		return -(rhs - lhs);
	}

	friend constexpr auto operator<=>(
		concatenate_view_iterator const & lhs,
		concatenate_view_iterator const & rhs
	) {
		BOUNDED_ASSERT(::containers::have_same_ends(lhs.m_range_views, rhs.m_range_views));
		return lhs.begin_iterators() <=> rhs.begin_iterators();
	}

	friend constexpr auto operator<=>(concatenate_view_iterator const lhs, std::default_sentinel_t const rhs) {
		return lhs == rhs ? std::strong_ordering::equal : std::strong_ordering::less;
	}


	friend constexpr auto operator==(
		concatenate_view_iterator const & lhs,
		concatenate_view_iterator const & rhs
	) -> bool {
		BOUNDED_ASSERT(::containers::have_same_ends(lhs.m_range_views, rhs.m_range_views));
		return lhs.begin_iterators() == rhs.begin_iterators();
	}

	friend constexpr auto operator==(concatenate_view_iterator const & lhs, std::default_sentinel_t) -> bool {
		auto const & [...ranges] = lhs.m_range_views;
		return (... and containers::is_empty(ranges));
	}

private:
	static constexpr auto max_index = bounded::constant<sizeof...(RangeViews)> - 1_bi;

	constexpr auto operator_star(auto const index) const -> reference {
		auto const & subrange = m_range_views[index];
		if constexpr (index == max_index) {
			return containers::front(subrange);
		} else if (!containers::is_empty(subrange)) {
			return containers::front(subrange);
		} else {
			return operator_star(index + 1_bi);
		}
	}

	constexpr auto begin_iterators() const {
		return tv::transform(
			[](auto const & range) -> decltype(auto) { return containers::begin(range); },
			m_range_views
		);
	}

	tv::tuple<RangeViews...> m_range_views;
};


template<typename... Ranges>
concept all_are_sized = (... and sized_range<Ranges>);

template<typename... Ranges>
concept all_are_statically_sized = all_are_sized<Ranges...> and (... and statically_sized_range<Ranges>);

export template<typename... Ranges>
struct concatenate_view {
	constexpr concatenate_view(Ranges && ... ranges):
		m_ranges(OPERATORS_FORWARD(ranges)...)
	{
	}
	
	constexpr auto begin() && {
		return begin_impl(std::move(m_ranges));
	}
	constexpr auto begin() const & requires(... and forward_range<Ranges const &>) {
		return begin_impl(m_ranges);
	}
	constexpr auto begin() & requires(... and forward_range<Ranges &>) {
		return begin_impl(m_ranges);
	}

	// `containers::end` would do the right thing without any member `end`
	// functions defined. However, the range-based for loop just checks if a
	// member begin and end are declared, so without these overloads a 
	// concatenate_view` of all `forward_random_access_range`s would not be
	// compatible.
	constexpr auto end() && requires(... and forward_random_access_range<Ranges>) {
		return std::move(*this).begin() + size();
	}
	constexpr auto end() const & requires(... and forward_random_access_range<Ranges const &>) {
		return begin() + size();
	}
	constexpr auto end() & requires(... and forward_random_access_range<Ranges &>) {
		return begin() + size();
	}
	static constexpr auto end() requires(... or !forward_random_access_range<Ranges>) {
		return std::default_sentinel;
	}

	static constexpr auto size() requires all_are_statically_sized<Ranges...> {
		return (... + std::remove_reference_t<Ranges>::size());
	}
	constexpr auto size() const requires all_are_sized<Ranges...> {
		auto const & [...ranges] = m_ranges;
		return (... + containers::size(ranges));
	}

	OPERATORS_BRACKET_SEQUENCE_RANGE_DEFINITIONS
private:
	static constexpr auto begin_impl(auto && ranges) {
		auto && [...range_pack] = ranges;
		return concatenate_view_iterator(subrange(
			containers::begin(OPERATORS_FORWARD(range_pack)),
			containers::end(OPERATORS_FORWARD(range_pack))
		)...);
	}
	tv::tuple<Ranges...> m_ranges;
};

template<typename... Ranges>
concatenate_view(Ranges && ...) -> concatenate_view<Ranges...>;

}	// namespace containers
