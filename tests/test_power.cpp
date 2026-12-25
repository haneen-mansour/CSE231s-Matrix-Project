#include <cassert>
#include <climits>
#include <cmath>
#include <iostream>
#include <string>
#include "../include/Matrix.h"
#include "../include/Complex.h"
using namespace std;

// Implemented in MatrixPower.cpp
bool parsePositiveInt(const string& text, int& value);

// Compare floating-point values with a small tolerance.
bool nearlyEqual(float a, float b) {
    return fabs(a - b) < 0.0001f;
}

// Check a complex number.
void checkComplex(const Complex& actual, float real, float imag) {
    assert(nearlyEqual(actual.getReal(), real));
    assert(nearlyEqual(actual.getImag(), imag));
}

// Check a 2x2 matrix.
void checkMatrix2x2(
    const Matrix& m,
    float a, float b,
    float c, float d
) {
    assert(m.rows() == 2);
    assert(m.cols() == 2);

    checkComplex(m.get(0, 0), a, 0);
    checkComplex(m.get(0, 1), b, 0);
    checkComplex(m.get(1, 0), c, 0);
    checkComplex(m.get(1, 1), d, 0);
}

int main() {
    Matrix A;
    Matrix result;

    assert(A.setSize(2, 2));

    // A = [1 1]
    //     [0 1]
    A.set(0, 0, Complex(1, 0));
    A.set(0, 1, Complex(1, 0));
    A.set(1, 0, Complex(0, 0));
    A.set(1, 1, Complex(1, 0));

    // TEST 1: Power 1
    assert(A.power(1, result));
    checkMatrix2x2(result, 1, 1, 0, 1);
    cout << "Test 1 passed: Power 1\n";

    // TEST 2: Power 2
    assert(A.power(2, result));
    checkMatrix2x2(result, 1, 2, 0, 1);
    cout << "Test 2 passed: Power 2\n";

    // TEST 3: Power 3
    assert(A.power(3, result));
    checkMatrix2x2(result, 1, 3, 0, 1);
    cout << "Test 3 passed: Power 3\n";

    // TEST 4: Power 4
    assert(A.power(4, result));
    checkMatrix2x2(result, 1, 4, 0, 1);
    cout << "Test 4 passed: Power 4\n";

    // TEST 5: Power 5
    assert(A.power(5, result));
    checkMatrix2x2(result, 1, 5, 0, 1);
    cout << "Test 5 passed: Power 5\n";

    // TEST 6: Zero exponent must be rejected
    assert(!A.power(0, result));
    cout << "Test 6 passed: Zero exponent rejected\n";

    // TEST 7: Negative exponent must be rejected
    assert(!A.power(-1, result));
    cout << "Test 7 passed: Negative exponent rejected\n";

    // TEST 8: Result must remain unchanged after rejected zero
    assert(result.identity(2));

    assert(!A.power(0, result));

    checkMatrix2x2(result, 1, 0, 0, 1);
    cout << "Test 8 passed: Zero rejection preserves result\n";

    // TEST 9: Result must remain unchanged after rejected negative
    assert(!A.power(-3, result));

    checkMatrix2x2(result, 1, 0, 0, 1);
    cout << "Test 9 passed: Negative rejection preserves result\n";

    // TEST 10: Non-square matrix rejected
    Matrix nonSquare;
    assert(nonSquare.setSize(2, 3));

    assert(!nonSquare.power(2, result));
    cout << "Test 10 passed: Non-square matrix rejected\n";

    // TEST 11: Input/output aliasing rejected
    Matrix alias = A;
    assert(!alias.power(2, alias));

    checkMatrix2x2(alias, 1, 1, 0, 1);
    cout << "Test 11 passed: Aliasing rejected\n";

    // TEST 12: Identity matrix raised to a positive power
    Matrix identity;
    assert(identity.identity(2));

    assert(identity.power(5, result));
    checkMatrix2x2(result, 1, 0, 0, 1);
    cout << "Test 12 passed: Identity power\n";

    // TEST 13: Zero matrix raised to a positive power
    Matrix zero;
    assert(zero.setSize(2, 2));

    assert(zero.power(3, result));
    checkMatrix2x2(result, 0, 0, 0, 0);
    cout << "Test 13 passed: Zero matrix power\n";

    // TEST 14: Complex-valued matrix
    Matrix complexMatrix;
    assert(complexMatrix.setSize(2, 2));

    // Diagonal matrix with i and 1
    complexMatrix.set(0, 0, Complex(0, 1));
    complexMatrix.set(0, 1, Complex(0, 0));
    complexMatrix.set(1, 0, Complex(0, 0));
    complexMatrix.set(1, 1, Complex(1, 0));

    assert(complexMatrix.power(2, result));

    checkComplex(result.get(0, 0), -1, 0);
    checkComplex(result.get(0, 1), 0, 0);
    checkComplex(result.get(1, 0), 0, 0);
    checkComplex(result.get(1, 1), 1, 0);

    cout << "Test 14 passed: Complex matrix power\n";

    // TEST 15: Parse valid positive integer
    int value = -1;

    assert(parsePositiveInt("5", value));
    assert(value == 5);
    cout << "Test 15 passed: Valid integer parsing\n";

    // TEST 16: Parse positive integer with whitespace and plus sign
    assert(parsePositiveInt("  +12  ", value));
    assert(value == 12);
    cout << "Test 16 passed: Whitespace and plus sign\n";

    // TEST 17: Reject zero in different forms
    assert(!parsePositiveInt("0", value));
    assert(!parsePositiveInt("000", value));
    assert(!parsePositiveInt("+0", value));
    assert(!parsePositiveInt("  0  ", value));
    cout << "Test 17 passed: Zero input rejected\n";

    // TEST 18: Reject negative and invalid input
    assert(!parsePositiveInt("-1", value));
    assert(!parsePositiveInt("abc", value));
    assert(!parsePositiveInt("1.5", value));
    assert(!parsePositiveInt("12x", value));
    cout << "Test 18 passed: Invalid input rejected\n";

    // TEST 19: Reject empty input
    assert(!parsePositiveInt("", value));
    assert(!parsePositiveInt("   ", value));
    assert(!parsePositiveInt("+", value));
    cout << "Test 19 passed: Empty input rejected\n";

    // TEST 20: Integer limits and overflow
    assert(parsePositiveInt(to_string(INT_MAX), value));
    assert(value == INT_MAX);

    assert(!parsePositiveInt("2147483648", value));
    cout << "Test 20 passed: Integer limits\n";

    cout << "\nAll 20 tests passed successfully!\n";

    return 0;
}