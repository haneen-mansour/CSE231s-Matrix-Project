# Deliverable 2 – Work Distribution & Assumptions

## 1. Team Task Distribution Table

| Student Name | Student ID | Class(es) / Function(s) Written | Test Main File | Branch Name |
| :--- | :--- | :--- | :--- | :--- |
| Member 1 (Name) | ID | `class Complex` (arithmetic, magnitude, token parser & formatter) | `tests/test_complex.cpp` | `feat/complex` |
| Member 2 (Name) | ID | `class Matrix` core, `parseMatrix()`, `toString()` | `tests/test_parser.cpp` | `feat/parser` |
| Member 3 (Name) | ID | `add()`, `subtract()`, `multiply()`, `transpose()` | `tests/test_basic_ops.cpp` | `feat/basic-ops` |
| Member 4 (Name) | ID | `determinant()` (Gaussian Elimination with Partial Pivoting) | `tests/test_determinant.cpp` | `feat/determinant` |
| Member 5 (Name) | ID | `inverse()` (Gauss-Jordan), `divide()` | `tests/test_inverse_div.cpp` | `feat/inverse-div` |
| Member 6 (Name) | ID | `power()` (Binary Exponentiation), `main()` | `tests/test_power.cpp` | `feat/power-main` |

---

## 2. Documented Assumptions

1. **Data Type & Precision:** All real and imaginary components are stored as `float`. Values with magnitude below epsilon (`1e-5f`) are treated as `0` for singularity detection and cleaning floating-point noise.
2. **Complex Number Input Format:** No spaces inside a single complex token (spaces separate columns). Valid forms: `a`, `a+bi`, `a-bi`, `bi`, `-bi`, `i`, `-i`.
3. **Transpose (`T`):** Standard algebraic transpose ($A^T$), not Hermitian conjugate transpose ($A^H$).
4. **Determinant (`D`) Output:** Outputs a bare scalar value (real or complex), not enclosed in brackets `[...]`.
5. **Immediate Error Handling:** Any invalid matrix string, unknown operator, dimension mismatch, non-square matrix (for `D`, `I`, `^`, or `B` in `/`), singular matrix (for `I` or `B` in `/`), or non-positive/non-integer power prints `ERROR` immediately and exits.

---

## 3. How We Used GitHub Copilot (Required by Project Guidelines)

*(Fill in concrete examples before submission—e.g., reviewing the design diagram, explaining Gaussian/Gauss-Jordan partial pivoting pseudocode, spotting parser bugs, and generating the `tests/` suite + `run_tests` script.)*
