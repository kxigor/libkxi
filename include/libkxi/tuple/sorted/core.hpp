#pragma once

#include <cstddef>
#include <libkxi/meta.hpp>
#include <libkxi/tuple/flat.hpp>
#include <libkxi/tuple/like/concepts.hpp>
#include <libkxi/utility.hpp>
#include <utility>

#include "fwd.hpp"

namespace kxi::tuple::sorted {

template <template <typename LHS, typename RHS> typename Pred>
template <typename... Types>
class Of<Pred>::Tuple {
  using SorterT = meta::Sort<Pred, flat::Tuple<Types...>>;
  using BaseTupleT = SorterT::SortedShellT;

 public:
  constexpr Tuple() = default;

  constexpr Tuple(const Tuple& /*unused*/) = default;

  constexpr Tuple(Tuple&& /*unused*/) = default;

  template <typename... Args>
  requires utility::concepts::PerfectCtorGuard<Tuple, Args...> &&
           (sizeof...(Args) == sizeof...(Types)) &&
           (utility::concepts::ConstructibleElement<Types, Args &&> && ...)
  constexpr Tuple(Args&&... args)
      : tuple_{[&]<std::size_t... Is>(std::index_sequence<Is...> /*unused*/) {
          auto tuple_args = flat::Forward(std::forward<Args>(args)...);
          return BaseTupleT{std::move(tuple_args)
                                .template Get<SorterT::kPermutation[Is]>()...};
        }(std::make_index_sequence<sizeof...(Args)>{})} {}

  constexpr ~Tuple() = default;

  constexpr Tuple& operator=(const Tuple& /*unused*/) = default;

  constexpr Tuple& operator=(Tuple&& /*unused*/) = default;

  template <std::size_t I, typename Self>
  requires(I < sizeof...(Types))
  constexpr decltype(auto) Get(this Self&& self) noexcept {
    return std::forward_like<Self>(self.tuple_)
        .template Get<SorterT::kInversePermutation[I]>();
  }

  template <typename T, typename Self>
  requires requires(BaseTupleT& tuple) { tuple.template Get<T>(); }
  constexpr decltype(auto) Get(this Self&& self) noexcept {
    return std::forward_like<Self>(self.tuple_).template Get<T>();
  }

  constexpr void Swap(Tuple& other) noexcept(
      noexcept(std::declval<BaseTupleT&>().Swap(std::declval<BaseTupleT&>())))
  requires like::concepts::SwappableTuple<BaseTupleT>
  {
    tuple_.Swap(other.tuple_);
  }

 private:
  BaseTupleT tuple_;
};

};  // namespace kxi::tuple::sorted
