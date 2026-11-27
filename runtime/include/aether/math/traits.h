// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_TRAITS_H_
#define AETHER_TRAITS_H_

#include <concepts>
#include <type_traits>

namespace aether {

template <typename T>
concept arithmetic = std::is_arithmetic_v<T>;

template <typename T>
concept is_math_array = requires(T a, T const b, std::size_t i) {
  typename T::aether_array;
  requires arithmetic<typename T::value_type>;
  typename T::template type<typename T::value_type>;
  { T::capacity } -> std::convertible_to<std::size_t>;
  { a[i] } -> std::same_as<typename T::value_type&>;
  { b[i] } -> std::same_as<typename T::value_type const&>;
};

template <typename Left, typename Right>
concept same_capacity_math_arrays =
  is_math_array<Left> && is_math_array<Right> && Left::capacity == Right::capacity;

template <typename T>
concept no_addition_math_array = requires {
  requires is_math_array<T>;
  typename T::no_addition;
};

template <typename T>
concept no_subtraction_math_array = requires {
  requires is_math_array<T>;
  typename T::no_subtraction;
};

template <typename T>
concept no_multiplication_math_array = requires {
  requires is_math_array<T>;
  typename T::no_multiplication;
};

template <typename T>
concept no_division_math_array = requires {
  requires is_math_array<T>;
  typename T::no_division;
};

} // namespace aether

#endif // AETHER_TRAITS_H_