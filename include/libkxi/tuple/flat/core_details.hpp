#pragma once

#include <concepts>
#include <cstddef>
#include <libkxi/meta.hpp>
#include <libkxi/utility.hpp>
#include <type_traits>
#include <utility>

namespace kxi::tuple::flat::details {

template <utility::concepts::IndexSequence IndexesCortage,
          meta::pack::concepts::PackHolder TypesCortage>
class TupleImpl;

template <std::size_t... Indexes, typename... Types>
class TupleImpl<std::index_sequence<Indexes...>,
                meta::pack::PackHolder<Types...>>
    : utility::IndexedType<Indexes, Types>... {
  using TypesCortage = meta::pack::PackHolder<Types...>;

 public:
  constexpr TupleImpl() = default;

  constexpr TupleImpl(const TupleImpl& /*unused*/) = default;

  constexpr TupleImpl(TupleImpl&& /*unused*/) = default;

  template <typename... Args>
  requires utility::concepts::PerfectCtorGuard<TupleImpl, Args...> &&
           (sizeof...(Args) == sizeof...(Types)) &&
           (utility::concepts::ConstructibleElement<Types, Args &&> && ...)
  constexpr TupleImpl(Args&&... args)
      : utility::IndexedType<Indexes, Types>{std::forward<Args>(args)}... {}

  constexpr ~TupleImpl() = default;

  constexpr TupleImpl& operator=(const TupleImpl& /*unused*/) = default;

  constexpr TupleImpl& operator=(TupleImpl&& /*unused*/) = default;

  template <std::size_t I, typename Self>
  requires(I < sizeof...(Types))
  constexpr decltype(auto) Get(this Self&& self) noexcept {
    using T = meta::TypeAtT<I, TypesCortage>;
    using BaseT = utility::CopyCVT<Self, utility::IndexedType<I, T>>;
    return std::forward_like<Self>(static_cast<BaseT&>(self)).Value();
  }

  template <typename T, typename Self>
  requires meta::concepts::Distinct<TypesCortage> &&
           (meta::CountV<T, TypesCortage> == 1)
  constexpr decltype(auto) Get(this Self&& self) noexcept {
    return std::forward<Self>(self)
        .template Get<meta::IndexOfV<T, TypesCortage>>();
  }

  constexpr void Swap(TupleImpl& other) noexcept(
      (std::is_nothrow_swappable_v<Types> && ...))
  requires(std::swappable<Types> && ...)
  {
    (std::ranges::swap(Get<Indexes>(), other.Get<Indexes>()), ...);
  }
};

}  // namespace kxi::tuple::flat::details
