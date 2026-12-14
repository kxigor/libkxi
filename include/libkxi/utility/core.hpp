#pragma once

#include <cstddef>
#include <type_traits>
#include <utility>

namespace kxi::utility {
template <typename From, typename To>
struct CopyConst {
  using type = To;
};

template <typename From, typename To>
struct CopyConst<const From, To> {
  using type = const To;
};

template <typename From, typename To>
using CopyConstT = CopyConst<From, To>::type;

namespace details {

template <typename From>
struct CopyCVImpl {
  template <typename To>
  using type = To;
};

template <typename From>
struct CopyCVImpl<const From> {
  template <typename To>
  using type = const To;
};

template <typename From>
struct CopyCVImpl<volatile From> {
  template <typename To>
  using type = volatile To;
};

template <typename From>
struct CopyCVImpl<const volatile From> {
  template <typename To>
  using type = const volatile To;
};

}  // namespace details

template <typename From, typename To>
using CopyCVT = details::CopyCVImpl<
    std::remove_reference_t<From>>::template type<std::remove_reference_t<To>>;

template <typename T>
struct IsIndexSequence : std::false_type {
  static constexpr const bool value = false;
};

template <std::size_t... Is>
struct IsIndexSequence<std::index_sequence<Is...>> {
  static constexpr const bool value = true;
};

template <typename T>
constexpr const bool IsIndexSequenceV = IsIndexSequence<T>::value;

namespace concepts {
template <typename Self, typename... Args>
concept PerfectCtorGuard =
    (sizeof...(Args) != 1) ||
    (!std::is_same_v<std::remove_cvref_t<Args>, Self> && ...);

template <typename T, typename... Args>
concept ConstructibleElement =
    std::is_constructible_v<T, Args...> &&
    (!std::reference_constructs_from_temporary_v<T, Args> && ...);

template <typename T>
concept IndexSequence = IsIndexSequenceV<T>;

}  // namespace concepts

template <std::size_t I, typename T>
struct IndexedType {
  static constexpr std::size_t kHolderNumber = I;
  using ValueT = T;

  constexpr IndexedType()
  requires std::is_default_constructible_v<ValueT>
  = default;

  constexpr IndexedType(const IndexedType& /*unused*/) = default;

  constexpr IndexedType(IndexedType&& /*unused*/) = default;

  template <typename... Args>
  requires utility::concepts::PerfectCtorGuard<IndexedType, Args...> &&
           utility::concepts::ConstructibleElement<ValueT, Args&&...>
  constexpr IndexedType(Args&&... args) : value_(std::forward<Args>(args)...) {}

  constexpr ~IndexedType() = default;

  constexpr IndexedType& operator=(const IndexedType& /*unused*/) = default;

  constexpr IndexedType& operator=(IndexedType&& /*unused*/) = default;

  template <typename Self>
  [[nodiscard]] constexpr decltype(auto) Value(this Self&& self) noexcept {
    if constexpr (std::is_reference_v<ValueT> &&
                  std::is_rvalue_reference_v<Self&&>) {
      return std::forward<ValueT>(self.value_);
    } else {
      return (std::forward<Self>(self).value_);
    }
  }

 private:
  [[no_unique_address]] ValueT value_{};
};

}  // namespace kxi::utility
