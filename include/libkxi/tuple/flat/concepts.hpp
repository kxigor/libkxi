#pragma once

#include <libkxi/meta.hpp>
#include <type_traits>

#include "fwd.hpp"

namespace kxi::tuple::flat {
template <typename T>
struct IsTuple : std::bool_constant<meta::concepts::AllSameShells<T, Tuple<>>> {
};

template <typename T>
inline constexpr bool IsTupleV = IsTuple<T>::value;

namespace concepts {
template <typename T>
concept Tuple = IsTupleV<T>;
}  // namespace concepts
}  // namespace kxi::tuple::flat
