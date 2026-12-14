#include <gtest/gtest.h>

#include <libkxi/tuple/compact.hpp>
#include <type_traits>
#include <utility>

namespace {

namespace compact = kxi::tuple::compact;

TEST(CompactTupleOps, MakeGetAndSwap) {
  auto a = compact::Make('a', 1);
  auto b = compact::Make('b', 2);
  static_assert(std::is_same_v<decltype(a), compact::Tuple<char, int>>);
  compact::Swap(a, b);
  EXPECT_EQ(compact::Get<0>(a), 'b');
  EXPECT_EQ(compact::Get<int>(b), 1);
}

TEST(CompactTupleOps, ForwardAndForwardInto) {
  char c = 'a';
  int i = 42;
  auto refs = compact::Forward(c, std::move(i));
  auto values = compact::ForwardInto(c, 7);
  static_assert(std::is_same_v<decltype(refs), compact::Tuple<char&, int&&>>);
  static_assert(std::is_same_v<decltype(values), compact::Tuple<char&, int>>);
  EXPECT_EQ(&compact::Get<1>(refs), &i);
  EXPECT_EQ(&compact::Get<0>(values), &c);
}

TEST(CompactTupleOps, CatAndSpanGetPreserveReferences) {
  char c = 'a';
  const auto refs = compact::Tie(c);
  auto result = compact::Cat(refs, compact::Make(42), compact::Tie(c));
  static_assert(
      std::is_same_v<decltype(result), compact::Tuple<char&, int, char&>>);
  compact::SpanGet<3>(refs, result) = 'b';
  EXPECT_EQ(c, 'b');
  EXPECT_EQ(&compact::Get<0>(result), &c);
  EXPECT_EQ(compact::Get<1>(result), 42);
}

}  // namespace
