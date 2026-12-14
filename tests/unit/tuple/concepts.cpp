#include <gtest/gtest.h>

#include <cstddef>
#include <libkxi/tuple.hpp>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>

namespace {

namespace flat = kxi::tuple::flat;
namespace like = kxi::tuple::like;
namespace compact = kxi::tuple::compact;

using kxi::tuple::flat::Tuple;
using kxi::tuple::like::concepts::DistinctTupleLike;
using kxi::tuple::like::concepts::SwappableTuple;
using kxi::tuple::like::concepts::TupleLike;

TEST(FlatTupleConcept, RecognizesOnlyFlatShell) {
  static_assert(flat::IsTuple<Tuple<>>::value);
  static_assert(flat::IsTupleV<const Tuple<int>&>);
  static_assert(flat::concepts::Tuple<volatile Tuple<int, int>&&>);
  static_assert(!flat::concepts::Tuple<compact::Tuple<int>>);
  static_assert(!flat::concepts::Tuple<std::tuple<int>>);
  static_assert(!flat::concepts::Tuple<void>);
}

template <std::size_t I, typename T>
concept HasIndexGet = requires(T& t) { t.template Get<I>(); };

template <typename Element, typename T>
concept HasTypeGet = requires(T& t) { t.template Get<Element>(); };

template <std::size_t I, typename T>
concept HasFreeIndexGet = requires(T& t) { like::Get<I>(t); };

template <typename Element, typename T>
concept HasFreeTypeGet = requires(T& t) { like::Get<Element>(t); };

template <std::size_t I, typename... Ts>
concept HasSpanGet = requires(Ts&... ts) { like::SpanGet<I>(ts...); };

template <typename... Ts>
concept HasCat = requires(Ts&... ts) { like::Cat(ts...); };

TEST(TupleConstraints, RejectsInvalidIndicesAndTypes) {
  static_assert(!HasIndexGet<0, Tuple<>>);
  static_assert(!HasIndexGet<1, compact::Tuple<int>>);
  static_assert(!HasFreeIndexGet<1, Tuple<int>>);
  static_assert(!HasFreeIndexGet<0, compact::Tuple<>>);
  static_assert(!HasTypeGet<double, Tuple<int>>);
  static_assert(!HasTypeGet<int, Tuple<int, int>>);
  static_assert(!HasTypeGet<double, compact::Tuple<int>>);
  static_assert(!HasFreeTypeGet<double, Tuple<int>>);
  static_assert(!HasFreeTypeGet<double, compact::Tuple<int>>);
}

TEST(TupleConstraints, ChecksSpanAcrossEmptyAndMixedShells) {
  static_assert(!HasSpanGet<0>);
  static_assert(!HasSpanGet<0, Tuple<>, Tuple<>>);
  static_assert(HasSpanGet<1, Tuple<int>, Tuple<>, compact::Tuple<double>>);
  static_assert(!HasSpanGet<2, Tuple<int>, Tuple<>, compact::Tuple<double>>);
  static_assert(!HasCat<>);
  static_assert(HasCat<Tuple<>, Tuple<>>);
  static_assert(!HasCat<Tuple<int>, compact::Tuple<int>>);
}

struct NoDefault {
  explicit NoDefault(int) {}
};

TEST(TupleConstraints, RequiresConstructibleElements) {
  static_assert(!std::is_default_constructible_v<Tuple<NoDefault>>);
  static_assert(std::is_constructible_v<Tuple<NoDefault>, int>);
  static_assert(!std::is_constructible_v<Tuple<int>, int, int>);
  static_assert(!std::is_constructible_v<Tuple<int, int>, int>);
  static_assert(!std::is_constructible_v<Tuple<int>, std::string>);
  static_assert(!std::is_constructible_v<compact::Tuple<int>, std::string>);
}

TEST(TupleConstraints, RejectsReferencesBoundToConversionTemporaries) {
  static_assert(!std::is_default_constructible_v<Tuple<int&>>);
  static_assert(!std::is_default_constructible_v<compact::Tuple<const int&>>);
  static_assert(!std::is_constructible_v<Tuple<int&>, int>);
  static_assert(!std::is_constructible_v<Tuple<const double&>, int&>);
  static_assert(!std::is_constructible_v<compact::Tuple<const double&>, int&>);
  static_assert(std::is_constructible_v<compact::Tuple<const int&>, int&>);
}

// =============================================================
// TupleLike — must expose meta::SizeV and .Get<I>() for every I
// =============================================================

TEST(LikeTupleLikeConcept, AcceptsFlatTupleEmpty) {
  EXPECT_TRUE(TupleLike<Tuple<>>);
}

TEST(LikeTupleLikeConcept, AcceptsFlatTuple) {
  EXPECT_TRUE((TupleLike<Tuple<int, double>>));
  EXPECT_TRUE((TupleLike<Tuple<int, double, char>>));
}

TEST(LikeTupleLikeConcept, RejectsRawTypes) {
  EXPECT_FALSE(TupleLike<int>);
  EXPECT_FALSE(TupleLike<void>);
}

TEST(LikeTupleLikeConcept, RejectsStdTuple) {
  // std::tuple uses the free std::get, not .Get<I>().
  EXPECT_FALSE((TupleLike<std::tuple<int, double>>));
}

TEST(LikeTupleLikeConcept, RejectsStdPair) {
  EXPECT_FALSE((TupleLike<std::pair<int, double>>));
}

// =============================================================
// SwappableTuple — TupleLike + has .Swap(other)
// =============================================================

TEST(LikeSwappableTupleConcept, AcceptsFlatTuple) {
  EXPECT_TRUE((SwappableTuple<Tuple<int, double>>));
}

TEST(LikeSwappableTupleConcept, RejectsRawType) {
  EXPECT_FALSE(SwappableTuple<int>);
}

TEST(LikeSwappableTupleConcept, RequiresSwappableElements) {
  static_assert(SwappableTuple<Tuple<>>);
  static_assert(SwappableTuple<Tuple<int&>>);
  static_assert(!SwappableTuple<Tuple<const int>>);
  static_assert(!SwappableTuple<compact::Tuple<int, const double&>>);
}

// =============================================================
// DistinctTupleLike — TupleLike + .Get<T>() for every type T
// =============================================================

TEST(LikeDistinctTupleLikeConcept, AcceptsTupleWithUniqueTypes) {
  EXPECT_TRUE((DistinctTupleLike<Tuple<int, double, char>>));
}

TEST(LikeDistinctTupleLikeConcept, RejectsRawType) {
  EXPECT_FALSE(DistinctTupleLike<int>);
}

TEST(LikeDistinctTupleLikeConcept, RejectsStdTuple) {
  EXPECT_FALSE((DistinctTupleLike<std::tuple<int, double>>));
}

TEST(LikeDistinctTupleLikeConcept, RejectsTupleWithDuplicateTypes) {
  EXPECT_FALSE((DistinctTupleLike<Tuple<int, int>>));
}

}  // namespace
