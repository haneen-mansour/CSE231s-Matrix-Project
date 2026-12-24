#include <iostream>
#include <string>
#include <cmath>
#include <climits>

#include "../include/Matrix.h"
#include "../include/Complex.h"

using namespace std;

int passed = 0;
int failed = 0;

// Compare complex numbers with a small tolerance
bool equalComplex(const Complex& a, const Complex& b) {
    const float EPS = 1e-3f;

    return fabs(a.getReal() - b.getReal()) < EPS &&
        fabs(a.getImag() - b.getImag()) < EPS;
}

// Compare two matrices
bool equalMatrix(const Matrix& A, const Matrix& B) {
    if (A.rows() != B.rows() || A.cols() != B.cols()) {
        return false;
    }

    for (int i = 0; i < A.rows(); ++i) {
        for (int j = 0; j < A.cols(); ++j) {
            if (!equalComplex(A.get(i, j), B.get(i, j))) {
                return false;
            }
        }
    }

    return true;
}

// Print PASS or FAIL
void check(bool condition, const string& testName) {
    if (condition) {
        cout << "[PASS] " << testName << endl;
        ++passed;
    }
    else {
        cout << "[FAIL] " << testName << endl;
        ++failed;
    }
}

int main() {

    // =====================================
    // TEST 1: Create a 2x2 matrix
    // =====================================

    Matrix A;
    A.setSize(2, 2);

    // A = [1 2]
    //     [3 4]

    A.set(0, 0, Complex(1));
    A.set(0, 1, Complex(2));
    A.set(1, 0, Complex(3));
    A.set(1, 1, Complex(4));

    Matrix result;
    Matrix expected;

    // =====================================
    // TEST 2: Power 0
    // =====================================

    expected.identity(2);

    check(A.power(0, result) &&
        equalMatrix(result, expected),
        "A^0 = Identity");

    // =====================================
    // TEST 3: Power 1
    // =====================================

    check(A.power(1, result) &&
        equalMatrix(result, A),
        "A^1 = A");

    // =====================================
    // TEST 4: Power 2
    // =====================================

    expected.setSize(2, 2);

    // A^2 = [7  10]
    //       [15 22]

    expected.set(0, 0, Complex(7));
    expected.set(0, 1, Complex(10));
    expected.set(1, 0, Complex(15));
    expected.set(1, 1, Complex(22));

    check(A.power(2, result) &&
        equalMatrix(result, expected),
        "A^2 correct");

    // =====================================
    // TEST 5: Power 3
    // =====================================

    // A^3 = [37 54]
    //       [81 118]

    expected.set(0, 0, Complex(37));
    expected.set(0, 1, Complex(54));
    expected.set(1, 0, Complex(81));
    expected.set(1, 1, Complex(118));

    check(A.power(3, result) &&
        equalMatrix(result, expected),
        "A^3 correct");

    // =====================================
    // TEST 6: Power 4
    // =====================================

    // A^4 = [199 290]
    //       [435 634]

    expected.set(0, 0, Complex(199));
    expected.set(0, 1, Complex(290));
    expected.set(1, 0, Complex(435));
    expected.set(1, 1, Complex(634));

    check(A.power(4, result) &&
        equalMatrix(result, expected),
        "A^4 correct");

    // =====================================
    // TEST 7: Power 5
    // =====================================

    // A^5 = [1069 1558]
    //       [2337 3406]

    expected.set(0, 0, Complex(1069));
    expected.set(0, 1, Complex(1558));
    expected.set(1, 0, Complex(2337));
    expected.set(1, 1, Complex(3406));

    check(A.power(5, result) &&
        equalMatrix(result, expected),
        "A^5 correct");

    // =====================================
    // TEST 8: Negative exponent
    // =====================================

    check(!A.power(-1, result),
        "Negative exponent rejected");

    // =====================================
    // TEST 9: Aliasing
    // =====================================

    check(!A.power(2, A),
        "Input/output aliasing rejected");

    // =====================================
    // TEST 10: Nonsquare matrix
    // =====================================

    Matrix rectangular;
    rectangular.setSize(2, 3);

    check(!rectangular.power(2, result),
        "Nonsquare matrix rejected");

    // =====================================
    // TEST 11: Complex-valued matrix
    // =====================================

    Matrix C;
    C.setSize(2, 2);

    // C = [i  0]
    //     [0  2]

    C.set(0, 0, Complex(0, 1));
    C.set(0, 1, Complex(0));
    C.set(1, 0, Complex(0));
    C.set(1, 1, Complex(2));

    // C^2 = [-1  0]
    //       [ 0  4]

    expected.setSize(2, 2);

    expected.set(0, 0, Complex(-1));
    expected.set(0, 1, Complex(0));
    expected.set(1, 0, Complex(0));
    expected.set(1, 1, Complex(4));

    check(C.power(2, result) &&
        equalMatrix(result, expected),
        "Complex matrix squared");

    // =====================================
    // TEST 12: parsePositiveInt
    // =====================================

    int value = -1;

    check(parsePositiveInt("0", value) && value == 0,
        "Parse zero");

    check(parsePositiveInt("123", value) && value == 123,
        "Parse positive integer");

    check(parsePositiveInt("+12", value) && value == 12,
        "Parse leading plus");

    check(parsePositiveInt("  7  ", value) && value == 7,
        "Parse surrounding whitespace");

    check(!parsePositiveInt("-3", value),
        "Reject negative integer");

    check(!parsePositiveInt("abc", value),
        "Reject letters");

    check(!parsePositiveInt("12x", value),
        "Reject mixed input");

    check(!parsePositiveInt("", value),
        "Reject empty input");

    check(!parsePositiveInt("2147483648", value),
        "Reject integer overflow");

    check(parsePositiveInt(to_string(INT_MAX), value) &&
        value == INT_MAX,
        "Accept INT_MAX");

    // =====================================
    // FINAL SUMMARY
    // =====================================

    cout << "\n========================\n";
    cout << "TEST SUMMARY\n";
    cout << "========================\n";

    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;

    if (failed == 0) {
        cout << "ALL TESTS PASSED!\n";
    }
    else {
        cout << "SOME TESTS FAILED!\n";
    }

    return failed == 0 ? 0 : 1;
}