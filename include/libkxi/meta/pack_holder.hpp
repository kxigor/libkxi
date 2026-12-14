#pragma once

#include <type_traits>

namespace kxi::meta::pack {

template <typename... Args>
struct PackHolder {};

namespace details {
template <typename T>
struct IsPackHolderImpl : std::false_type {};

template <typename... Types>
struct IsPackHolderImpl<PackHolder<Types...>> : std::true_type {};
}  // namespace details

template <typename T>
using IsPackHolder = details::IsPackHolderImpl<std::remove_cvref_t<T>>;

template <typename T>
inline constexpr auto IsPackHolderV = IsPackHolder<T>::value;

namespace concepts {
template <typename T>
concept PackHolder = IsPackHolderV<T>;
}  // namespace concepts

}  // namespace kxi::meta::pack
