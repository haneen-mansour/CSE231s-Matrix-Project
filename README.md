# CSE231s — Complex Matrix Calculator (C++)

A modular C++17 command-line calculator for **real and complex `float` matrices** up to **100×100**, built for **CSE231s – Computer Programming (Fall 2026)** at the Faculty of Engineering, Ain Shams University.

---

## Features

- **Real & Complex Support:** Full `float` complex arithmetic across every operator (supports both standard `i` and Electrical Engineering `j` notation on input, e.g., `3+4i`, `3+4j`, `-i`, `-2.5`).
- **Scalable up to 100×100:**
  - **$O(N^3)$ Gaussian Elimination** with row-swap sign tracking for Determinant (`D`).
  - **$O(N^3)$ Gauss-Jordan Elimination** with partial pivoting on `[A | I]` for Inverse (`I`).
  - **$O(N^3 \log x)$ Binary Exponentiation** for Matrix Power (`^`).
- **Strict I/O & Error Handling:** Zero user prompts, clean 4-decimal output formatting without trailing zeros or `-0` artifacts, and immediate uppercase `ERROR` exit on any invalid syntax, dimension mismatch, non-square matrix, singular inverse/division, or non-positive exponent.
- **Verified with 180 Automated Tests:** 140 individual unit tests across all 6 modules + 40 end-to-end CLI tests (`180 / 180 PASS`, compiles cleanly with `-Wall -Wextra`).

---

## Supported Operators

| Operator | Operation | Input Required | Notes |
| :---: | :--- | :--- | :--- |
| `+` | Addition | Matrix A, `+`, Matrix B | Requires identical dimensions |
| `-` | Subtraction | Matrix A, `-`, Matrix B | Requires identical dimensions |
| `*` | Multiplication | Matrix A, `*`, Matrix B | Requires `A.cols == B.rows` |
| `^` | Power ($A^x$) | Matrix A, `^`, integer $x$ | Requires square matrix & positive integer $x \ge 1$ |
| `T` | Transpose ($A^T$) | Matrix A, `T` | Works on any valid matrix size |
| `D` | Determinant | Matrix A, `D` | Requires square matrix; outputs bare scalar value (`0` if singular) |
| `I` | Inverse ($A^{-1}$) | Matrix A, `I` | Requires square, non-singular matrix |
| `/` | Division ($A \cdot B^{-1}$) | Matrix A, `/`, Matrix B | Requires `B` square & invertible, and `A.cols == B.rows` |

---

## Input / Output Format

Matrices are entered on a single line enclosed in `[...]`, with rows separated by `;` and elements separated by spaces (no spaces inside a single complex number).

**Example — Matrix Inverse (`I`):**
```text
[1 -2.5;4 5.2]
I
```
**Output:**
```text
[0.3421 0.1645;-0.2632 0.0658]
```

**Example — Complex Division (`/`):**
```text
[1+i 2;0 3-i]
/
[1+i 2;0 3-i]
```
**Output:**
```text
[1 0;0 1]
```

---

## Build & Run

### Compile the Full Program
```bash
g++ -std=c++17 -Wall -Wextra src/*.cpp -o matrix
./matrix
```
*(On Windows PowerShell, use `-o matrix.exe` and `.\matrix.exe`.)*

### Run the 40-Case End-to-End Test Suite
```bash
./run_tests
```

### Run Individual Module Unit Tests
```bash
g++ -std=c++17 src/Complex.cpp tests/test_complex.cpp -o t1 && ./t1
g++ -std=c++17 src/Complex.cpp src/MatrixCore.cpp tests/test_parser.cpp -o t2 && ./t2
g++ -std=c++17 src/Complex.cpp src/MatrixCore.cpp src/MatrixBasicOps.cpp src/MatrixInverse.cpp tests/test_MatrixBasicOps.cpp -o t3 && ./t3
g++ -std=c++17 src/Complex.cpp src/MatrixCore.cpp src/MatrixDeterminant.cpp tests/test_determinant.cpp -o t4 && ./t4
g++ -std=c++17 src/Complex.cpp src/MatrixCore.cpp src/MatrixInverse.cpp tests/test_inverse.cpp -o t5 && ./t5
g++ -std=c++17 src/Complex.cpp src/MatrixCore.cpp src/MatrixPower.cpp tests/test_power.cpp -o t6 && ./t6
```

---

## Project Structure

```text
CSE231s-Matrix-Project/
├── include/
│   ├── Complex.h                 # Complex number class declaration
│   └── Matrix.h                  # Matrix class & operation contract
├── src/
│   ├── Complex.cpp               # Complex arithmetic, parsing (i/j) & 4 d.p. formatting
│   ├── MatrixCore.cpp            # 100x100 storage, validation, identity, parse & toString
│   ├── MatrixBasicOps.cpp        # +, -, *, T, /
│   ├── MatrixDeterminant.cpp     # Determinant (Gaussian Elimination)
│   ├── MatrixInverse.cpp         # Inverse (Gauss-Jordan with Partial Pivoting)
│   ├── MatrixPower.cpp           # Matrix power (Binary Exponentiation) & positive-int parser
│   └── main.cpp                  # CLI controller & strict ERROR handling
├── tests/
│   ├── test_complex.cpp          # 39 unit tests
│   ├── test_parser.cpp           # 44 unit tests
│   ├── test_MatrixBasicOps.cpp   # 7 unit tests
│   ├── test_determinant.cpp      # 22 unit tests
│   ├── test_inverse.cpp          # 8 unit tests
│   ├── test_power.cpp            # 20 unit tests
│   └── 01..40_{input,expected}.txt # 40 end-to-end CLI test cases
├── docs/
│   └── task_distribution.md      # Team roles, assumptions & AI usage documentation
└── run_tests                     # Automated CLI test runner
```

---

## Team Members

| Member | Student ID | Module |
| :--- | :---: | :--- |
| Haneen Mohamed Ahmed Mansour | 2501434 | `Complex` class (`Complex.h`, `Complex.cpp`) |
| Rodayna Mohamed Farouk Mohamed | 2500259 | `Matrix` core, parser & formatter (`Matrix.h`, `MatrixCore.cpp`) |
| Malak Mohamed Fathy | 2501213 | Basic operations (`+ - * T /`) & 40-case CLI test suite |
| Hana Mohamed Fahmy | 2501289 | Determinant (`MatrixDeterminant.cpp`) |
| Menna Allah Ashraf | 2501182 | Inverse (`MatrixInverse.cpp`) |
| Fatema Alzhraa Mahmoud | 2500527 | Power & `main()` (`MatrixPower.cpp`, `main.cpp`) |
