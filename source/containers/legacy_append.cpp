// Copyright David Stone 2023.
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)

module;

#include <operators/forward.hpp>

export module containers.legacy_append;

import containers.algorithms.transform;
import containers.is_container;
import containers.legacy_range;

import std_module;

namespace containers {

export template<typename Target, typename Source>
constexpr auto legacy_append(Target & target, Source && source) -> void {
	auto transformed = [&]() -> decltype(auto) {
		if constexpr (is_container<Source>) {
			return containers::transform(source, [](auto & value) -> auto && { return std::move(value); });
		} else {
			return OPERATORS_FORWARD(source);
		}
	};
	target.append_range(::containers::legacy_range(transformed()));
}

} // namespace containers
