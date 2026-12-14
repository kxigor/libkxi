#pragma once

#include <cstddef>

#include "core.hpp"
#include "pack_holder.hpp"  // IWYU pragma: export

namespace kxi::meta::pack {

template <std::size_t I, typename... Types>
using TypeAt = meta::TypeAt<I, PackHolder<Types...>>;

template <std::size_t I, typename... Types>
using TypeAtT = TypeAt<I, Types...>::type;

template <typename T, typename... Types>
using Count = meta::Count<T, PackHolder<Types...>>;

template <typename T, typename... Types>
inline constexpr std::size_t CountV = Count<T, Types...>::value;

template <typename... Types>
using IsDistinct = meta::IsDistinct<PackHolder<Types...>>;

template <typename... Types>
inline constexpr auto IsDistinctV = IsDistinct<Types...>::value;

namespace concepts {
template <typename... Types>
concept Distinct = IsDistinctV<Types...>;
}  // namespace concepts

template <typename T, typename... Types>
requires concepts::Distinct<Types...>
using IndexOf = meta::IndexOf<T, PackHolder<Types...>>;

template <typename T, typename... Types>
requires concepts::Distinct<Types...>
inline constexpr const std::size_t IndexOfV = IndexOf<T, Types...>::value;

};  // namespace kxi::meta::pack
