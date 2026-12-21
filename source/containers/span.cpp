// Copyright David Stone 2026.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

export module containers.span;

import containers.begin_end;
export import containers.common_iterator_functions;
import containers.contiguous_range;
import containers.data;
import containers.index_type;
import containers.iter_reference_t;
import containers.maximum_array_size;
import containers.random_access_sentinel_for;
import containers.range_reference_t;
import containers.range_size_t;
import containers.size;
import containers.to_address;

import bounded;
import numeric_traits;
import std_module;

using namespace bounded::literal;

namespace containers {

template<typename U, typename T>
concept element_compatible = bounded::convertible_to<std::remove_reference_t<U>(*)[], T(*)[]>;

template<typename T>
concept is_constant = numeric_traits::min_value<T> == numeric_traits::max_value<T>;

export template<typename T, bounded::bounded_integer Size = array_size_type<T>>
struct span {
	span() = default;

	template<contiguous_range Range> requires(
		element_compatible<range_reference_t<Range>, T> and
		bounded::constructible_from<Size, range_size_t<Range>>
	)
	constexpr span(Range && r):
		m_data(containers::data(r)),
		m_size(containers::size(r))
	{
	}

	template<element_compatible<T> U>
	constexpr span(std::span<U> r) requires std::same_as<Size, array_size_type<T>>:
		m_data(containers::data(r)),
		m_size(bounded::assume_in_range<Size>(containers::size(r)))
	{
	}

	template<to_addressable Iterator>
		requires element_compatible<iter_reference_t<Iterator>, T>
	constexpr span(Iterator const first, Size const size_):
		m_data(containers::to_address(first)),
		m_size(size_)
	{
	}

	template<to_addressable Iterator, random_access_sentinel_for<Iterator> Sentinel>
		requires element_compatible<iter_reference_t<Iterator>, T>
	constexpr span(Iterator const first, Sentinel const last):
		m_data(containers::to_address(first)),
		m_size(bounded::increase_min<0>(last - first))
	{
	}

	constexpr auto data() const -> T * {
		return m_data;
	}
	static constexpr auto size() -> Size requires(is_constant<Size>) {
		return Size();
	}
	constexpr auto size() const -> Size requires(!is_constant<Size>) {
		return m_size;
	}

	constexpr auto operator[](bounded::integer<0, maximum_array_size<T>> const index) const -> T & {
		return *(data() + index);
	}
	
	constexpr operator std::span<T>() const {
		return std::span<T>(data(), static_cast<std::size_t>(size()));
	}
	constexpr operator std::span<T const>() const requires(!std::same_as<T, T const>) {
		return std::span<T>(data(), static_cast<std::size_t>(size()));
	}

private:
	T * m_data = nullptr;
	[[no_unique_address]] Size m_size = 0_bi;
};

template<typename Range>
span(Range &&) -> span<
	std::remove_reference_t<range_reference_t<Range>>,
	range_size_t<Range>
>;

template<typename T>
span(std::span<T>) -> span<T>;

template<typename Iterator, bounded::bounded_integer Size>
span(Iterator, Size) -> span<
	std::remove_reference_t<iter_reference_t<Iterator>>,
	Size
>;

template<typename Iterator>
span(Iterator, auto) -> span<std::remove_reference_t<iter_reference_t<Iterator>>>;

} // namespace containers
