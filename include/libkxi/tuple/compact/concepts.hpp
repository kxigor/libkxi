#pragma once

#include <libkxi/meta.hpp>
#include <type_traits>

#include "core.hpp"

namespace kxi::tuple::compact {
template <typename T>
struct IsCompactTuple
    : std::bool_constant<meta::concepts::AllSameShells<T, CompactTuple<>>> {};

template <typename T>
inline constexpr bool IsCompactTupleV = IsCompactTuple<T>::value;

namespace concepts {
template <typename T>
concept CompactTuple = IsCompactTupleV<T>;
}  // namespace concepts
}  // namespace kxi::tuple::compact
