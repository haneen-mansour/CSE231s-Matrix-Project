#include <iostream>
#include "../include/Matrix.h"

bool approxEqual(const Complex& a, const Complex& b, float eps = 1e-4f) {
    return (a - b).isZero(eps);
}

bool matricesEqual(const Matrix& a, const Matrix& b, float eps = 1e-4f) {
    if (!a.sameSize(b)) return false;
    for (int r = 0; r < a.rows(); ++r) {
        for (int c = 0; c < a.cols(); ++c) {
            if (!approxEqual(a.get(r, c), b.get(r, c), eps)) return false;
        }
    }
    return true;
}

void printResult(const char* testName, bool passed) {
    std::cout << testName << ": " << (passed ? "PASS" : "FAIL") << '\n';
}

int main() {
    Matrix A, B, res, expected;

    // Sample 2x2 Complex Matrices
    A.setSize(2, 2);
    A.set(0, 0, Complex(1, 2));  A.set(0, 1, Complex(3, 0));
    A.set(1, 0, Complex(0, 0));  A.set(1, 1, Complex(2, -1));

    B.setSize(2, 2);
    B.set(0, 0, Complex(2, 0));  B.set(0, 1, Complex(1, -1));
    B.set(1, 0, Complex(0, 4));  B.set(1, 1, Complex(1, 0));

    // 1. Addition (+)
    expected.setSize(2, 2);
    expected.set(0, 0, Complex(3, 2));  expected.set(0, 1, Complex(4, -1));
    expected.set(1, 0, Complex(0, 4));  expected.set(1, 1, Complex(3, -1));
    printResult("Add (+)", A.add(B, res) && matricesEqual(res, expected));

    // 2. Subtraction (-)
    expected.set(0, 0, Complex(-1, 2)); expected.set(0, 1, Complex(2, 1));
    expected.set(1, 0, Complex(0, -4)); expected.set(1, 1, Complex(1, -1));
    printResult("Sub (-)", A.sub(B, res) && matricesEqual(res, expected));

    // 3. Multiplication (*)
    expected.set(0, 0, Complex(2, 16)); expected.set(0, 1, Complex(6, 1));
    expected.set(1, 0, Complex(4, 8));  expected.set(1, 1, Complex(2, -1));
    printResult("Multiply (*)", A.multiply(B, res) && matricesEqual(res, expected));

    // 4. Transpose (T) — PDF Example 3: [1 -2.5;4 5.2] -> [1 4;-2.5 5.2]
    Matrix T_in, T_exp;
    T_in.setSize(2, 2);
    T_in.set(0, 0, Complex(1.0f, 0.0f));  T_in.set(0, 1, Complex(-2.5f, 0.0f));
    T_in.set(1, 0, Complex(4.0f, 0.0f));  T_in.set(1, 1, Complex(5.2f, 0.0f));

    T_exp.setSize(2, 2);
    T_exp.set(0, 0, Complex(1.0f, 0.0f));  T_exp.set(0, 1, Complex(4.0f, 0.0f));
    T_exp.set(1, 0, Complex(-2.5f, 0.0f)); T_exp.set(1, 1, Complex(5.2f, 0.0f));
    printResult("Transpose (T)", T_in.transpose(res) && matricesEqual(res, T_exp));

    // 5. Division (/) — (A * B) / B == A
    Matrix prod;
    A.multiply(B, prod);
    printResult("Divide (/)", prod.divide(B, res) && matricesEqual(res, A));

    // 6. Error checks (dimension mismatch & singular divisor)
    Matrix badAdd, badMul, singular;
    badAdd.setSize(2, 3);
    badMul.setSize(3, 2);
    singular.setSize(2, 2); // all zeros
    printResult("Dimension Mismatch ERROR", !A.add(badAdd, res) && !A.multiply(badMul, res));
    printResult("Singular Divide ERROR", !A.divide(singular, res));

    return 0;
}
