// test_determinant.cpp - Member 4 (Hana) standalone test for Matrix::determinant()
#include <iostream>
#include <cmath>
#include <string>
#include "../include/Matrix.h"
using namespace std;

int main() {
    int passed = 0;
    int total = 0;

    // 1. Standard & Complex Exact Cases (string comparison)
    string matIn[] = {
        "[1 -2.5;4 5.2]",                   // 1. PDF Example 4
        "[7-3i]",                           // 2. 1x1 complex
        "[0 2;3 4]",                        // 3. 2x2 zero on diagonal (1 row swap)
        "[0 1 0;0 0 1;1 0 0]",              // 4. 3x3 cyclic permutation (2 row swaps -> +1)
        "[0 0 2;0 3 0;4 0 0]",              // 5. 3x3 anti-diagonal (1 swap -> -24)
        "[1 2 3;0 4 5;1 0 6]",              // 6. 3x3 real
        "[1+i 2;3 1-i]",                    // 7. 2x2 complex -> real result (-4)
        "[i 1;2 3+i]",                      // 8. 2x2 complex -> complex result (-3+3i)
        "[1+i 2-i 0;3 i 1;0 2 1-i]",        // 9. 3x3 full complex -> -5+9i
        "[i 0 0;0 i 0;0 0 i]",              // 10. 3x3 pure imaginary -> -i
        "[0 i;i 0]",                        // 11. 2x2 pure imaginary with swap -> 1
        "[-0.5 1.5;2 -4]",                  // 12. Negative & fractional floats -> -1
        "[1 2;2 4]",                        // 13. Singular 2x2 -> 0
        "[0 0 0;0 0 0;0 0 0]",              // 14. All-zero 3x3 -> 0
        "[1 0 2;3 0 4;5 0 6]",              // 15. Zero middle column -> 0
        "[1 i 2;2 1 -i;1+2i 2i 3]"          // 16. Linearly dependent 3x3 complex -> 0
    };
    string matExp[] = {
        "15.2", "7-3i", "-6", "1", "-24", "22", "-4", "-3+3i",
        "-5+9i", "-i", "1", "-1", "0", "0", "0", "0"
    };

    for (int k = 0; k < 16; k++) {
        total++;
        Matrix m;
        Complex det;
        bool ok = m.parse(matIn[k]) && m.determinant(det);
        if (ok && det.toString() == matExp[k]) {
            cout << "PASS #" << (k + 1) << ": det = " << det.toString() << endl;
            passed++;
        } else {
            cout << "FAIL #" << (k + 1) << ": expected " << matExp[k]
                 << ", got " << (ok ? det.toString() : "ERROR") << endl;
        }
    }

    // 17. Tiny pivot near zero: [0.0001 1;1 1] -> -0.9999
    {
        total++;
        Matrix m;
        Complex det;
        m.parse("[0.0001 1;1 1]");
        bool ok = m.determinant(det);
        if (ok && fabs(det.getReal() - (-0.9999f)) < 1e-3f && fabs(det.getImag()) < 1e-4f) {
            cout << "PASS #17: Tiny pivot -> " << det.toString() << endl;
            passed++;
        } else {
            cout << "FAIL #17: Tiny pivot -> expected ~-0.9999, got " << det.toString() << endl;
        }
    }

    // 18. Original matrix is NOT mutated (calling determinant twice gives same result)
    {
        total++;
        Matrix m;
        Complex d1, d2;
        m.parse("[1 2 3;0 4 5;1 0 6]");
        string before = m.toString();
        bool ok = m.determinant(d1) && m.determinant(d2);
        if (ok && d1.toString() == "22" && d2.toString() == "22" && m.toString() == before) {
            cout << "PASS #18: Original matrix unchanged after 2 calls" << endl;
            passed++;
        } else {
            cout << "FAIL #18: Matrix mutated or inconsistent result" << endl;
        }
    }

    // 19. Non-square matrix (PDF Example 7) -> must reject
    {
        total++;
        Matrix m;
        Complex det;
        m.parse("[1 -2.5 10;4 5.2 12]");
        if (!m.determinant(det)) {
            cout << "PASS #19: Rejected non-square (PDF Example 7)" << endl;
            passed++;
        } else {
            cout << "FAIL #19: Should reject non-square" << endl;
        }
    }

    // 20. Non-square 1x100 & 100x1 -> must reject
    {
        total++;
        Matrix rowMat, colMat;
        Complex det;
        rowMat.setSize(1, 100);
        colMat.setSize(100, 1);
        if (!rowMat.determinant(det) && !colMat.determinant(det)) {
            cout << "PASS #20: Rejected 1x100 and 100x1 non-square" << endl;
            passed++;
        } else {
            cout << "FAIL #20: Should reject 1x100 / 100x1" << endl;
        }
    }

    // 21. Empty 0x0 matrix -> must reject
    {
        total++;
        Matrix m;
        Complex det;
        if (!m.determinant(det)) {
            cout << "PASS #21: Rejected empty 0x0 matrix" << endl;
            passed++;
        } else {
            cout << "FAIL #21: Should reject empty matrix" << endl;
        }
    }

    // 22. 100x100 Complex Upper-Triangular Stress Test -> (2+3i)*(1-i) = 5+i
    {
        total++;
        Matrix m;
        Complex det;
        m.identity(100);
        m.set(0, 0, Complex(2, 3));
        m.set(99, 99, Complex(1, -1));
        m.set(0, 50, Complex(7, -4));   // non-zero above diagonal (doesn't change det)
        m.set(10, 99, Complex(-3, 2));
        if (m.determinant(det) && det.toString() == "5+i") {
            cout << "PASS #22: 100x100 complex triangular -> " << det.toString() << endl;
            passed++;
        } else {
            cout << "FAIL #22: 100x100 complex -> expected 5+i, got " << det.toString() << endl;
        }
    }

    cout << "\nResult: " << passed << " / " << total << " tests passed!" << endl;
    return 0;
}
