#include <gtest/gtest.h>

#include <libkxi/tuple/flat.hpp>
#include <libkxi/tuple/like.hpp>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>

namespace {

using kxi::tuple::flat::Tuple;

// Helper: check that Get returns the expected qualified type
// For member Get with explicit deducing this:
//   lvalue       -> T&
//   const lvalue -> const T&
//   rvalue       -> T&&
//   const rvalue -> const T&&

// --- Member Get by index ---

TEST(TupleQualifiers, GetByIndex_Lvalue) {
  Tuple<int, std::string> t(1, "hello");
  decltype(auto) v = t.template Get<0>();
  EXPECT_TRUE((std::is_same_v<decltype(v), int&>));
  v = 42;
  EXPECT_EQ(t.template Get<0>(), 42);
}

TEST(TupleQualifiers, GetByIndex_ConstLvalue) {
  const Tuple<int, std::string> t(1, "hello");
  decltype(auto) v = t.template Get<0>();
  EXPECT_TRUE((std::is_same_v<decltype(v), const int&>));
  EXPECT_EQ(v, 1);
}

TEST(TupleQualifiers, GetByIndex_Rvalue) {
  Tuple<int, std::string> t(1, "hello");
  decltype(auto) v = std::move(t).template Get<1>();
  EXPECT_TRUE((std::is_same_v<decltype(v), std::string&&>));
}

TEST(TupleQualifiers, GetByIndex_ConstRvalue) {
  const Tuple<int, std::string> t(1, "hello");
  decltype(auto) v = std::move(t).template Get<1>();
  EXPECT_TRUE((std::is_same_v<decltype(v), const std::string&&>));
}

// --- Member Get by type ---

TEST(TupleQualifiers, GetByType_Lvalue) {
  Tuple<int, double> t(1, 2.0);
  decltype(auto) v = t.template Get<int>();
  EXPECT_TRUE((std::is_same_v<decltype(v), int&>));
}

TEST(TupleQualifiers, GetByType_ConstLvalue) {
  const Tuple<int, double> t(1, 2.0);
  decltype(auto) v = t.template Get<int>();
  EXPECT_TRUE((std::is_same_v<decltype(v), const int&>));
}

TEST(TupleQualifiers, GetByType_Rvalue) {
  Tuple<int, double> t(1, 2.0);
  decltype(auto) v = std::move(t).template Get<int>();
  EXPECT_TRUE((std::is_same_v<decltype(v), int&&>));
}

TEST(TupleQualifiers, GetByType_ConstRvalue) {
  const Tuple<int, double> t(1, 2.0);
  decltype(auto) v = std::move(t).template Get<int>();
  EXPECT_TRUE((std::is_same_v<decltype(v), const int&&>));
}

// --- Free Get by index ---

TEST(TupleQualifiers, FreeGetByIndex_Lvalue) {
  Tuple<int, double> t(1, 2.0);
  decltype(auto) v = kxi::tuple::like::Get<0>(t);
  EXPECT_TRUE((std::is_same_v<decltype(v), int&>));
}

TEST(TupleQualifiers, FreeGetByIndex_ConstLvalue) {
  const Tuple<int, double> t(1, 2.0);
  decltype(auto) v = kxi::tuple::like::Get<0>(t);
  EXPECT_TRUE((std::is_same_v<decltype(v), const int&>));
}

TEST(TupleQualifiers, FreeGetByIndex_Rvalue) {
  Tuple<int, double> t(1, 2.0);
  decltype(auto) v = kxi::tuple::like::Get<0>(std::move(t));
  EXPECT_TRUE((std::is_same_v<decltype(v), int&&>));
}

TEST(TupleQualifiers, FreeGetByIndex_ConstRvalue) {
  const Tuple<int, double> t(1, 2.0);
  decltype(auto) v = kxi::tuple::like::Get<0>(std::move(t));
  EXPECT_TRUE((std::is_same_v<decltype(v), const int&&>));
}

// --- Free Get by type ---

TEST(TupleQualifiers, FreeGetByType_Lvalue) {
  Tuple<int, double> t(1, 2.0);
  decltype(auto) v = kxi::tuple::like::Get<int>(t);
  EXPECT_TRUE((std::is_same_v<decltype(v), int&>));
}

TEST(TupleQualifiers, FreeGetByType_ConstLvalue) {
  const Tuple<int, double> t(1, 2.0);
  decltype(auto) v = kxi::tuple::like::Get<int>(t);
  EXPECT_TRUE((std::is_same_v<decltype(v), const int&>));
}

TEST(TupleQualifiers, FreeGetByType_Rvalue) {
  Tuple<int, double> t(1, 2.0);
  decltype(auto) v = kxi::tuple::like::Get<int>(std::move(t));
  EXPECT_TRUE((std::is_same_v<decltype(v), int&&>));
}

TEST(TupleQualifiers, FreeGetByType_ConstRvalue) {
  const Tuple<int, double> t(1, 2.0);
  decltype(auto) v = kxi::tuple::like::Get<int>(std::move(t));
  EXPECT_TRUE((std::is_same_v<decltype(v), const int&&>));
}

// --- Tuple holding references ---

TEST(TupleQualifiers, HoldsLvalueRef) {
  int x = 10;
  Tuple<int&> t(x);
  t.template Get<0>() = 42;
  EXPECT_EQ(x, 42);
}

TEST(TupleQualifiers, HoldsConstLvalueRef) {
  const int x = 10;
  Tuple<const int&> t(x);
  EXPECT_EQ(t.template Get<0>(), 10);
  EXPECT_TRUE((std::is_same_v<decltype(t.template Get<0>()), const int&>));
}

TEST(TupleQualifiers, LvalueReferenceSurvivesConstAndTemporaryTuple) {
  namespace flat = kxi::tuple::flat;
  auto p = std::make_unique<int>(42);
  using Ref = std::unique_ptr<int>&;
  const auto refs = flat::Tie(p);
  static_assert(std::is_same_v<decltype(refs.Get<0>()), Ref>);
  static_assert(std::is_same_v<decltype(std::move(refs).Get<Ref>()), Ref>);
  static_assert(std::is_same_v<decltype(flat::Get<0>(flat::Tie(p))), Ref>);
  auto result = flat::Cat(refs, flat::Tie(p));
  EXPECT_EQ(&result.Get<0>(), &p);
  EXPECT_EQ(&result.Get<1>(), &p);
}

TEST(TupleQualifiers, RvalueReferenceFollowsTupleCategoryOnly) {
  using Refs = Tuple<int&&>;
  static_assert(std::is_same_v<decltype(std::declval<Refs&>().Get<0>()), int&>);
  static_assert(
      std::is_same_v<decltype(std::declval<const Refs&>().Get<0>()), int&>);
  static_assert(
      std::is_same_v<decltype(std::declval<Refs&&>().Get<0>()), int&&>);
  static_assert(
      std::is_same_v<decltype(std::declval<const Refs&&>().Get<0>()), int&&>);
}

// --- Volatile qualifier ---

TEST(TupleQualifiers, GetByIndex_VolatileLvalue) {
  volatile Tuple<int, double> t(1, 2.0);
  decltype(auto) v = t.template Get<0>();
  EXPECT_TRUE((std::is_same_v<decltype(v), volatile int&>));
}

TEST(TupleQualifiers, GetByIndex_ConstVolatileLvalue) {
  const volatile Tuple<int, double> t(1, 2.0);
  decltype(auto) v = t.template Get<0>();
  EXPECT_TRUE((std::is_same_v<decltype(v), const volatile int&>));
}

}  // namespace
