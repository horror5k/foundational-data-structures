# Templated Vector

A generic resizable array implemented from scratch in C++ using templates, with a custom bounds-checked iterator.

## Overview

`Vector<T>` mirrors the interface of `std::vector` with a focus on type safety, move semantics, and minimal dependencies. Designed to work with any default-constructible, moveable type.

## Features

- Full value semantics: copy constructor, copy assignment, move constructor, move assignment
- Amortized O(1) `push_back` with doubling growth strategy
- Bounds-checked `at()` and iterator operations that throw on out-of-range access
- Unchecked `operator[]` for performance-critical access
- Custom `Iterator` inner class supporting both range-based and index-based for loops
- `erase(start, end)`, `swap_elements`, `resize`, `clear`
- `operator==`, `operator!=`, `operator<<`

## Interface

```cpp
Vector<int> v;
v.push_back(1);
v.push_back(2);
v.push_back(3);

v[0];          // unchecked access
v.at(0);       // bounds-checked, throws if out of range
v.front();
v.back();
v.pop_back();  // throws if empty

for (auto& x : v) { ... }  // range-based for loop
```

## Complexity

| Operation | Time |
|---|---|
| push_back | O(1) amortized |
| pop_back | O(1) |
| operator[] / at | O(1) |
| erase | O(n) |
| resize | O(n) |
| operator== | O(n) |

## Files

- `include/ics_vector.hpp` — complete `Vector<T>` and `Vector<T>::Iterator` implementation (header-only)
- `include/vector_exception.hpp` — exception class used for out-of-bounds and container mismatch errors

## Usage

Header-only — just include it in your project:
```cpp
#include "ics_vector.hpp"
```

No compilation step needed for the library itself.