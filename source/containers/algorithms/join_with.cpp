// Copyright David Stone 2023.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

module;

#include <bounded/no_unique_address.hpp>

#include <operators/forward.hpp>

export module containers.algorithms.join_with;

import containers.algorithms.accumulate;
import containers.algorithms.transform;
import containers.begin_end;
export import containers.common_iterator_functions;
import containers.forward_range;
import containers.is_empty;
import containers.iter_difference_t;
import containers.iter_reference_t;
import containers.iter_value_t;
import containers.iterator_t;
import containers.linear_size;
import containers.range;
import containers.range_reference_t;
import containers.range_size_t;
import containers.range_value_t;
import containers.sentinel_t;
import containers.size;
import containers.sized_range;

import bounded;
import std_module;
import tv;

namespace containers {
using namespace bounded::literal;

template<typename Range>
struct with_inner_range {
	with_inner_range() = default;
	with_inner_range(with_inner_range &&) = default;
	with_inner_range(with_inner_range const &) = delete;
	auto operator=(with_inner_range &&) & -> with_inner_range & = default;
	auto operator=(with_inner_range const &) & -> with_inner_range & = delete;

	constexpr auto set(auto const & outer_it) & -> void {
		m_range.emplace([&] { return *outer_it; });
		m_it = containers::begin(std::move(*m_range));
	}

	constexpr auto dereference() const -> decltype(auto) {
		return *m_it;
	}

	constexpr auto increment() & -> void {
		++m_it;
	}

	constexpr auto is_empty() const -> bool {
		return m_it == containers::end(*m_range);
	}

private:
	[[BOUNDED_NO_UNIQUE_ADDRESS]] tv::optional<Range> m_range{};
	[[BOUNDED_NO_UNIQUE_ADDRESS]] iterator_t<Range> m_it{};
};

template<typename Range> requires std::is_reference_v<Range>
struct with_inner_range<Range> {
};

template<typename Range>
struct with_inner_range_iterator {
	constexpr with_inner_range_iterator(with_inner_range<Range> & range, auto const & outer_it) {
		range.set(outer_it);
	}
	static constexpr auto dereference(with_inner_range<Range> & range) -> decltype(auto) {
		return range.dereference();
	}
	static constexpr auto increment(with_inner_range<Range> & range) -> void {
		range.increment();
	}
	static constexpr auto is_empty(with_inner_range<Range> const & range) -> bool {
		return range.is_empty();
	}
};

template<typename Range> requires std::is_reference_v<Range>
struct with_inner_range_iterator<Range> {
	template<typename RQualified>
	constexpr with_inner_range_iterator(with_inner_range<RQualified>, auto const & outer_it):
		with_inner_range_iterator(*outer_it)
	{
	}
	template<typename RQualified>
	constexpr auto dereference(with_inner_range<RQualified>) const -> decltype(auto) {
		return *m_it;
	}
	template<typename RQualified>
	constexpr auto increment(with_inner_range<RQualified>) & -> void {
		++m_it;
	}
	template<typename RQualified>
	constexpr auto is_empty(with_inner_range<RQualified>) const -> bool {
		return m_it == m_last;
	}

private:
	constexpr explicit with_inner_range_iterator(auto && value):
		m_it(containers::begin(OPERATORS_FORWARD(value))),
		m_last(containers::end(OPERATORS_FORWARD(value)))
	{
	}
	[[BOUNDED_NO_UNIQUE_ADDRESS]] iterator_t<Range> m_it;
	[[BOUNDED_NO_UNIQUE_ADDRESS]] sentinel_t<Range> m_last;
};

template<typename Joiner, typename Iterator>
struct join_with_diff_t {
	using type = std::ptrdiff_t;
};

template<typename Joiner, typename Iterator> requires(
	bounded::bounded_integer<iter_difference_t<Iterator>> and
	bounded::bounded_integer<range_size_t<iter_value_t<Iterator>>> and
	bounded::bounded_integer<range_size_t<Joiner>>
)
struct join_with_diff_t<Joiner, Iterator> {
	using type = decltype(
		(
			bounded::declval<iter_difference_t<Iterator>>() *
			bounded::declval<range_size_t<iter_value_t<Iterator>>>()
		) +
		bounded::max(
			0_bi,
			(bounded::declval<iter_difference_t<Iterator>>() - 1_bi) *
			bounded::declval<range_size_t<Joiner>>()
		)
	);
};

// TODO: It's possible to more efficiently add and subtract iterators
template<typename JW, typename Iterator, typename Sentinel>
struct join_with_iterator {
private:
	using inner_it = with_inner_range_iterator<iter_reference_t<Iterator>>;
	using joiner_it = iterator_t<typename JW::joiner_t const>;
public:
	using difference_type = typename join_with_diff_t<typename JW::joiner_t, Iterator>::type;
	using reference_type = bounded::common_type_and_value_category<
		decltype(bounded::declval<inner_it>().dereference(bounded::declval<JW &>().m_inner)),
		iter_reference_t<joiner_it>
	>;

	explicit constexpr join_with_iterator(
		JW & jw,
		Iterator it,
		Sentinel last
	):
		m_jw(jw),
		m_outer_it(std::move(it)),
		m_outer_last(std::move(last)),
		m_inner(joiner_it(containers::end(jw.m_joiner)))
	{
		normalize();
	}

	constexpr auto operator*() const -> reference_type {
		return tv::visit(m_inner, tv::overload(
			[&](inner_it const & it) -> reference_type {
				return it.dereference(m_jw.get().m_inner);
			},
			[&](joiner_it const & it) -> reference_type {
				return *it;
			}
		));
	}
	friend constexpr auto operator+(join_with_iterator lhs, bounded::constant_t<1>) -> join_with_iterator {
		tv::visit(lhs.m_inner, tv::overload(
			[&](inner_it & it) {
				it.increment(lhs.m_jw.get().m_inner);
			},
			[&](joiner_it & it) {
				++it;
			}
		));
		lhs.normalize();
		return lhs;
	}
	friend constexpr auto operator==(join_with_iterator const & lhs, std::default_sentinel_t) -> bool {
		return lhs.m_outer_it == lhs.m_outer_last;
	}

private:
	using inner_t = tv::variant<inner_it, joiner_it>;

	struct do_normalize {
		constexpr auto operator()(inner_it const & it) const -> bool {
			if (!it.is_empty(outer.m_jw.get().m_inner)) {
				return true;
			}
			++outer.m_outer_it;
			outer.m_inner.emplace([&] -> joiner_it {
				return containers::begin(outer.m_jw.get().m_joiner);
			});
			return false;
		}
		constexpr auto operator()(joiner_it const & it) const -> bool {
			if (it != containers::end(outer.m_jw.get().m_joiner)) {
				return true;
			}
			outer.m_inner.emplace([&] {
				return inner_it(outer.m_jw.get().m_inner, outer.m_outer_it);
			});
			return false;
		}
		join_with_iterator & outer;
	};
	constexpr auto normalize() & -> void {
		auto const visitor = do_normalize(*this);
		while (*this != std::default_sentinel) {
			auto const is_normalized = tv::visit(m_inner, visitor);
			if (is_normalized) {
				break;
			}
		}
	}

	[[BOUNDED_NO_UNIQUE_ADDRESS]] std::reference_wrapper<JW> m_jw;
	[[BOUNDED_NO_UNIQUE_ADDRESS]] Iterator m_outer_it;
	[[BOUNDED_NO_UNIQUE_ADDRESS]] Sentinel m_outer_last;
	[[BOUNDED_NO_UNIQUE_ADDRESS]] inner_t m_inner;
};

export template<range Range, forward_range Joiner>
struct join_with {
	explicit constexpr join_with(Range && range, Joiner && joiner):
		m_range(OPERATORS_FORWARD(range)),
		m_joiner(OPERATORS_FORWARD(joiner))
	{
	}
	constexpr auto begin() const & requires std::is_reference_v<range_reference_t<Range const &>> {
		return join_with_iterator(
			*this,
			containers::begin(m_range),
			containers::end(m_range)
		);
	}
	constexpr auto begin() & requires std::is_reference_v<range_reference_t<Range &>> {
		return join_with_iterator(
			*this,
			containers::begin(m_range),
			containers::end(m_range)
		);
	}
	constexpr auto begin() && {
		return join_with_iterator(
			*this,
			containers::begin(std::move(m_range)),
			containers::end(std::move(m_range))
		);
	}
	// TODO: Support bidirectional?
	static constexpr auto end() {
		return std::default_sentinel;
	}

	static constexpr auto size() requires(
		statically_sized_range<Range> and
		statically_sized_range<range_value_t<Range>> and
		statically_sized_range<Joiner>
	) {
		using outer = std::remove_reference_t<Range>;
		using inner = range_value_t<Range>;
		using joiner = std::remove_reference_t<Joiner>;
		auto const outer_size = outer::size();
		return outer_size * inner::size() + (outer_size - 1_bi) * joiner::size();
	}

	constexpr auto linear_size() const {
		using size_type = range_size_t<join_with>;
		if (containers::is_empty(m_range)) {
			return size_type(0_bi);
		}
		using total_element_size_t = decltype(
			bounded::declval<range_size_t<Range>>() *
			bounded::declval<range_size_t<range_reference_t<Range>>>()
		);
		struct partial_t {
			total_element_size_t total_element_size;
			range_size_t<Range> outer_range_size;
		};
		auto const partial = [&] {
			if constexpr (sized_range<Range>) {
				return partial_t(
					containers::sum(containers::transform(m_range, containers::linear_size)),
					containers::size(m_range)
				);
			} else {
				auto total_element_size = total_element_size_t(0_bi);
				auto outer_range_size = range_size_t<Range>(0_bi);
				for (auto const & inner : m_range) {
					total_element_size += containers::linear_size(inner);
					++outer_range_size;
				}
				return partial_t(total_element_size, outer_range_size);
			}
		}();
		auto const number_of_joiners = bounded::assume_non_negative(partial.outer_range_size - size_type(1_bi));
		auto const total_joiner_size = number_of_joiners * containers::linear_size(m_joiner);
		return bounded::assume_in_range<size_type>(partial.total_element_size + total_joiner_size);
	}
private:
	template<typename JW, typename Iterator, typename Sentinel>
	friend struct join_with_iterator;
	using joiner_t = Joiner;

	[[BOUNDED_NO_UNIQUE_ADDRESS]] Range m_range;
	[[BOUNDED_NO_UNIQUE_ADDRESS]] Joiner m_joiner;
	[[BOUNDED_NO_UNIQUE_ADDRESS]] with_inner_range<range_reference_t<Range>> m_inner;
};

template<range Range, forward_range Joiner>
join_with(Range &&, Joiner &&) -> join_with<Range, Joiner>;

} // namespace containers