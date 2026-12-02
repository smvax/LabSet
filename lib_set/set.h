// Copyright 2026 smvax

#ifndef LIB_SET_SET_H_
#define LIB_SET_SET_H_

#include <stdexcept>  // For exceptions
#include <iostream>  // For ostream
#include <algorithm>  // For max
#include <utility>  // For move
#include <string>  // For string
#include <vector>  // For vector

#include "../lib_bitfield/bitfield.h"

class Set {
  BitField _bitfield;

 public:
  explicit Set(size_t);
  Set(std::initializer_list<int>);
  Set(const Set&);  // NOT noexcept
  // Because internal class uses allocation
  Set(Set&&) noexcept;
  explicit Set(const BitField&);
  explicit Set(BitField&&) noexcept;

  inline size_t max_power() const noexcept;
  inline bool get_element(int) const;

  inline void insert(int);
  inline void erase(int);

  explicit operator const BitField&() const noexcept;

  Set& operator+=(int);
  Set& operator-=(int);
  Set operator+(const Set&) const;
  Set operator-(const Set&) const;
  Set operator*(const Set&) const;
  Set& operator+=(const Set&);
  Set& operator-=(const Set&);
  Set& operator*=(const Set&);
  Set operator-() const;  // Unary
  Set& operator=(const Set&);
  Set& operator=(Set&&) noexcept;

  friend std::ostream& operator<<(std::ostream&, const Set&);
  friend std::istream& operator>>(std::istream&, Set&);
};

inline size_t Set::max_power() const noexcept {
    return _bitfield.get_length();
}
inline bool Set::get_element(int elem) const {
  try {
    return _bitfield.get_bit(static_cast<size_t>(elem - 1));
    // Throws in get_bit when elem is wrong
  } catch (...) {
    throw std::out_of_range("ERROR: Element out of range!");
  }
}

inline void Set::insert(int elem) {
  if (elem < 1) {
    throw std::invalid_argument("ERROR: Element must be a natural number!");
  }
  // If eleme > max_power, BitField throws
  _bitfield.set_bit(elem - 1);
}
inline void Set::erase(int elem) {
  if (elem < 1) {
    throw std::invalid_argument("ERROR: Element must be a natural number!");
  }
  // If element > max_power, BitField throws
  _bitfield.reset_bit(elem - 1);
}

#endif  // LIB_SET_SET_H_
