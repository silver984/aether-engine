// Copyright (c) 2026 silver984 (https://github.com/silver984)
// SPDX-License-Identifier: GPL-3.0

#ifndef AETHER_MATH_ARRAY_H_
#define AETHER_MATH_ARRAY_H_

#include <aether/math/operations.h>
#include <aether/math/traits.h>

#include <cstddef>
#include <utility>

namespace aether {

template <template <arithmetic> typename Derived, arithmetic ValueType, std::size_t Capacity>
class math_array {
 public:
  using aether_math_array = void;
  using value_type        = ValueType;

  template <arithmetic T>
  using type = Derived<T>;

  template <is_math_array Self>
  [[nodiscard]] constexpr decltype(auto) operator+(this Self&& self) {
    return std::forward_like<Self>(self);
  }

  template <is_math_array Self>
  [[nodiscard]] constexpr auto operator-(this Self const& self) {
    Self out;
    for (std::size_t i = 0; i < Capacity; ++i) {
      out[i] = -(self[i]);
    }
    return out;
  }

  template <is_math_array Self, typename Rhs>
    requires(!no_addition_math_array<Self>) &&
            (same_capacity_math_arrays<Self, Rhs> || arithmetic<Rhs>)
  [[nodiscard]] constexpr auto operator+(this Self const& self, Rhs const& rhs) {
    if constexpr (requires(typename Self::addition a) {
                    requires std::is_default_constructible_v<typename Self::addition>;
                    a(self, rhs);
                  }) {
      using custom_addition = typename Self::addition;
      custom_addition operation{};
      return operation(self, rhs);
    } else {
      return std::forward_like<Self>(self).template evaluate<addition>(rhs);
    }
  }

  template <is_math_array Self, typename Rhs>
    requires(!no_subtraction_math_array<Self>) &&
            (same_capacity_math_arrays<Self, Rhs> || arithmetic<Rhs>)
  [[nodiscard]] constexpr auto operator-(this Self const& self, Rhs const& rhs) {
    if constexpr (requires(typename Self::subtraction a) {
                    requires std::is_default_constructible_v<typename Self::subtraction>;
                    a(self, rhs);
                  }) {
      using custom_subtraction = typename Self::custom_subtraction;
      custom_subtraction operation{};
      return operation(self, rhs);
    } else {
      return std::forward_like<Self>(self).template evaluate<subtraction>(rhs);
    }
  }

  template <is_math_array Self, typename Rhs>
    requires(!no_multiplication_math_array<Self>) &&
            (same_capacity_math_arrays<Self, Rhs> || arithmetic<Rhs>)
  [[nodiscard]] constexpr auto operator*(this Self const& self, Rhs const& rhs) {
    if constexpr (requires(typename Self::multiplication a) {
                    requires std::is_default_constructible_v<typename Self::multiplication>;
                    a(self, rhs);
                  }) {
      using custom_multiplication = typename Self::multiplication;
      custom_multiplication operation{};
      return operation(self, rhs);
    } else {
      return std::forward_like<Self>(self).template evaluate<multiplication>(rhs);
    }
  }

  template <is_math_array Self, typename Rhs>
    requires(!no_division_math_array<Self>) &&
            (same_capacity_math_arrays<Self, Rhs> || arithmetic<Rhs>)
  [[nodiscard]] constexpr auto operator/(this Self const& self, Rhs const& rhs) {
    if constexpr (requires(typename Self::division a) {
                    requires std::is_default_constructible_v<typename Self::division>;
                    a(self, rhs);
                  }) {
      using custom_division = typename Self::division;
      custom_division operation{};
      return operation(self, rhs);
    } else {
      return std::forward_like<Self>(self).template evaluate<division>(rhs);
    }
  }

  // TODO(silver984): All other operators

  static constexpr std::size_t capacity = Capacity;

 private:
  template <typename Operation, is_math_array Self, typename Rhs>
    requires(same_capacity_math_arrays<Self, Rhs> || arithmetic<Rhs>)
  [[nodiscard]] constexpr auto evaluate(this Self const& self, Rhs const& rhs) {
    Operation operation{};
    if constexpr (same_capacity_math_arrays<Self, Rhs>) {
      using common_value_type = std::common_type_t<ValueType, typename Rhs::value_type>;
      Derived<common_value_type> out{};
      for (std::size_t i = 0; i < Capacity; ++i) {
        out[i] = operation(static_cast<common_value_type>(self[i]),
                           static_cast<common_value_type>(rhs[i]));
      }
      return out;
    } else {
      using common_value_type = std::common_type_t<ValueType, Rhs>;
      Derived<common_value_type> out{};
      for (std::size_t i = 0; i < Capacity; ++i) {
        out[i] =
          operation(static_cast<common_value_type>(self[i]), static_cast<common_value_type>(rhs));
      }
      return out;
    }
  }

  template <typename Operation, is_math_array Self, typename Rhs>
    requires(same_capacity_math_arrays<Self, Rhs> || arithmetic<Rhs>)
  constexpr decltype(auto) perform(this Self& self, Rhs const& rhs) {
    Operation operation{};
    for (std::size_t i = 0; i < Capacity; ++i) {
      if constexpr (same_capacity_math_arrays<Self, Rhs>) {
        operation(self[i], static_cast<ValueType>(rhs[i]));
      } else {
        operation(self[i], static_cast<ValueType>(rhs));
      }
    }
    return std::forward_like<Self>(self);
  }
};

} // namespace aether

#endif // AETHER_MATH_ARRAY_H_