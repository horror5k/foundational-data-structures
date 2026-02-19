# Number Theory and Matrix Operations

Two independent C++ programs covering number theory utilities and matrix arithmetic.

## Program 1 — Number Operations

An interactive menu-driven program that applies arithmetic transformations to an integer and checks primality after each operation.

**Operations supported:**
- Double the number
- Reverse digits
- Raise to power (2, 3, or 4)
- Sum digits
- Raise first digit to the power of the second
- Raise first two digits to the power of the third

**Includes:** overflow detection, zero-exit guard, and automatic floor of 10 for single-digit results.

### Files
- `include/gen_number.h` + `src/gen_number.cpp` — number generation and transformations
- `include/print_menu.h` + `src/print_menu.cpp` — menu display
- `include/post_process.h` + `src/post_process.cpp` — primality check and post-processing
- `demo/main.cpp` — interactive driver

### Building
```bash
g++ -std=c++17 -I include src/gen_number.cpp src/post_process.cpp src/print_menu.cpp demo/main.cpp -o run
./run
```

---

## Program 2 — Matrix Operations

Reads two matrices from a file and supports addition, subtraction, multiplication, transpose, and 3×3 determinant.

**Operations:**
- Addition and subtraction (requires matching dimensions)
- Multiplication (requires A columns == B rows)
- Transpose
- Determinant (3×3 matrices only)

### Files
- `include/matrix.h` — function declarations
- `src/matrix.cpp` — all matrix operation implementations
- `demo/input.txt` — sample input file (two matrices)
- `demo/main.cpp` — driver

### Input Format
```
3         ← rows
3         ← cols
1 2 3     ← matrix values
4 5 6
7 8 9
... (repeated for second matrix)
```

### Building
```bash
g++ -std=c++17 -I include src/matrix.cpp demo/main_2.cpp -o run
./run < demo/input.txt
```

## Complexity

| Operation       | Time         |
|----------------|--------------|
| Addition / Subtraction | O(m×n) |
| Multiplication  | O(m×n×p)     |
| Transpose       | O(m×n)       |
| Determinant 3×3 | O(1)         |
| Primality check | O(√n)        |