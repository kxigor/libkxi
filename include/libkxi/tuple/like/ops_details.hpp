#pragma once

#include <cstddef>
#include <libkxi/meta.hpp>
#include <libkxi/tuple/flat/core.hpp>
#include <utility>

#include "concepts.hpp"

namespace kxi::tuple::like::details {
template <concepts::TupleLike... TuplesT>
struct SpanGetHelper {
  using RefsTupleT = flat::Tuple<TuplesT&...>;

  template <std::size_t I>
  [[nodiscard]] static constexpr decltype(auto) Get(RefsTupleT& refs) {
    static constexpr auto kPos = meta::LocateIndexV<I, TuplesT...>;

    using TargetTupleT = meta::pack::TypeAtT<kPos.list_pos, TuplesT...>;

    return std::forward<TargetTupleT>(refs.template Get<kPos.list_pos>())
        .template Get<kPos.elem_pos>();
  }
};
}  // namespace kxi::tuple::like::details
