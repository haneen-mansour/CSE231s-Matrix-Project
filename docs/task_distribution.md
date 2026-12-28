# Deliverable 2 – Work Distribution & Assumptions

## 1. Team Task Distribution Table

| Student Name | Student ID | Class(es) / Function(s) Written | Test Main File |
| :--- | :--- | :--- | :--- |
| Haneen Mohamed Ahmed Mansour | 2501434 | `class Complex` (`+`, `-`, `*`, `/`, `abs()`, `isZero()`, `toString()`, `parse()`), `operator<<` | `tests/test_complex.cpp` |
| Rodayna Mohamed Farouk Mohamed | 2500259 | `class Matrix` core (`Matrix()`, `rows()`, `cols()`, `setSize()`, `get()`, `set()`, `isSquare()`, `sameSize()`, `identity()`, `parse()`, `toString()`) | `tests/test_parser.cpp` |
| Malak Mohamed Fathy | 2501213 | `Matrix::add()`, `sub()`, `multiply()`, `transpose()`, `divide()` + 40-case CLI test suite & `run_tests` | `tests/test_MatrixBasicOps.cpp` |
| Hana Mohamed Fahmy | 2501289 | `Matrix::determinant()` (Gaussian Elimination with row swaps), `swapNumbers()` | `tests/test_determinant.cpp` |
| Menna Allah Ashraf | 2501182 | `Matrix::inverse()` (Gauss-Jordan Elimination on `[A \| I]` with partial pivoting) | `tests/test_inverse.cpp` |
| Fatema Alzhraa Mahmoud | 2500527 | `Matrix::power()` (Binary Exponentiation), `parsePositiveInt()`, `main()` | `tests/test_power.cpp` |

---

## 2. Documented Assumptions & Complex Formatting Rules

1. **Data Type & Precision:** All real and imaginary components are stored as 32-bit `float`. Values with magnitude below `1e-5f` are treated as `0` in `isZero()` for singular-matrix detection and to eliminate `-0` or tiny floating-point noise after Gaussian / Gauss-Jordan elimination.
2. **Division-by-Zero Guard (`Complex::operator/`):** If the denominator $c^2 + d^2 < 10^{-12}$, `operator/` safely returns `Complex(0, 0)` to prevent `NaN`/`inf` or runtime crashes.
3. **Output Rounding Format (`Complex::toString`):** Decimals (with magnitude `< 10000`) are rounded to 4 decimal places (`round(x * 10000.0f) / 10000.0f`) and formatted via `std::ostringstream` with no trailing zeros (e.g., `15.2` prints as `15.2`, while `0.342105` prints as `0.3421`, matching PDF Example 5).
4. **Complex Number Input Format (`Complex::parse`):** Individual tokens contain no internal spaces (spaces separate columns). Valid forms include pure real (`5`, `-2.5`, `0`), pure imaginary (`i`, `-i`, `+i`, `-2.5i`), and full complex (`3+4i`, `-3-4i`, `3+i`, `3-i`). Both standard `i` and Electrical Engineering `j` notation (`3+4j`, `-j`, `-2.5j`) are accepted on input; output always uses `i`.
5. **Transpose (`T`) & Determinant (`D`):** `T` computes the standard algebraic transpose ($A^T$). `D` prints a bare scalar value (not inside `[...]`) and outputs `0` for singular square matrices.
6. **Positive Integer Power (`^`) & Immediate Error Handling:** `^` strictly requires a positive integer ($x \ge 1$); `0`, negative numbers, decimals, or non-numeric strings output `ERROR`. Any malformed matrix string, unknown operator, dimension mismatch, non-square matrix (for `D`, `I`, `^`, or `B` in `/`), or singular matrix (for `I` or `B` in `/`) prints uppercase `ERROR` immediately and exits.

---

## 3. How We Used AI

In accordance with the course guidelines, AI assistance (GitHub Copilot and chat review) was used strictly as an engineering assistant—not to generate our program for us:

- **Architecture & Interface Review:** Verified our 6-member modular design and header contracts (`Complex.h` and `Matrix.h`) so every member could develop independently with zero merge conflicts.
- **Concept Explanations & Debugging:** Clarified C++ concepts (header guards, operator overloading, `ostringstream`, and partial pivoting) and reviewed our own code to pinpoint subtle bugs (such as missing `return true` in `Complex::parse()`, include paths, and Windows CRLF `\r` trimming on the operator line in `main.cpp`).
- **Test Generation & Verification:** Generated comprehensive edge-case unit tests and the 40-file end-to-end automated CLI test suite (`tests/01`–`40` and `run_tests`), with all expected outputs verified against hand calculations and the official PDF examples (**180 / 180 tests passing**).
