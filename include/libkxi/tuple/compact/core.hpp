#pragma once

#include <libkxi/tuple/sorted.hpp>
#include <libkxi/utility.hpp>
#include <type_traits>

namespace kxi::tuple::compact {

template <typename LHS, typename RHS>
struct CompactPredicat
    : std::bool_constant<(alignof(utility::IndexedType<0, LHS>) >
                          alignof(utility::IndexedType<0, RHS>))> {};

template <typename... Args>
using Tuple = sorted::Of<CompactPredicat>::Tuple<Args...>;

template <typename... Args>
using CompactTuple = Tuple<Args...>;

}  // namespace kxi::tuple::compact
