// test_complex.cpp - Member 1 standalone test for class Complex
#include <iostream>
#include <cmath>
#include <string>
#include "../include/Complex.h"
using namespace std;

int main() {
    int passed = 0;
    int total = 0;

    // 1. Arithmetic & divide-by-zero guard
    Complex a(3, 4), b(1, -2);

    total++;
    if ((a + b).toString() == "4+2i") { cout << "PASS: Add" << endl; passed++; }
    else cout << "FAIL: Add -> " << (a + b).toString() << endl;

    total++;
    if ((a - b).toString() == "2+6i") { cout << "PASS: Sub" << endl; passed++; }
    else cout << "FAIL: Sub -> " << (a - b).toString() << endl;

    total++;
    if ((a * b).toString() == "11-2i") { cout << "PASS: Mul" << endl; passed++; }
    else cout << "FAIL: Mul -> " << (a * b).toString() << endl;

    total++;
    if ((a / b).toString() == "-1+2i") { cout << "PASS: Div" << endl; passed++; }
    else cout << "FAIL: Div -> " << (a / b).toString() << endl;

    total++;
    if ((a / Complex(0, 0)).toString() == "0") { cout << "PASS: Div by 0 guard" << endl; passed++; }
    else cout << "FAIL: Div by 0 guard" << endl;

    // 2. abs() & isZero()
    total++;
    if (fabs(a.abs() - 5.0f) < 1e-4f) { cout << "PASS: abs(3+4i)" << endl; passed++; }
    else cout << "FAIL: abs(3+4i)" << endl;

    total++;
    if (Complex(1e-6f, -1e-6f).isZero() && !a.isZero()) { cout << "PASS: isZero()" << endl; passed++; }
    else cout << "FAIL: isZero()" << endl;

    // 3. toString() edge cases (pure real, -0 noise, i, -i, 3-i, 4 d.p. rounding)
    Complex fmtIn[]   = { Complex(15.2f, 0), Complex(-1e-7f, 1e-7f), Complex(0, 1), Complex(0, -1), Complex(3, -1), Complex(0, -2.5f), Complex(0.342105f, 0), Complex(-0.263158f, 0.0657895f) };
    string  fmtExp[]  = { "15.2",            "0",                    "i",           "-i",           "3-i",          "-2.5i",           "0.3421",              "-0.2632+0.0658i" };
    for (int k = 0; k < 8; k++) {
        total++;
        string actual = fmtIn[k].toString();
        if (actual == fmtExp[k]) { cout << "PASS: toString -> " << actual << endl; passed++; }
        else cout << "FAIL: toString expected " << fmtExp[k] << " got " << actual << endl;
    }

    // 4. parse() valid cases (supports both 'i' and Electrical Engineering 'j')
    string validIn[]  = { "5", "-2.5", "0", "3+4i", "-3-4i", "i", "-i", "+i", "-2.5i", "3+i", "3-i", "3+4j", "-j", "-2.5j" };
    string validExp[] = { "5", "-2.5", "0", "3+4i", "-3-4i", "i", "-i",  "i", "-2.5i", "3+i", "3-i", "3+4i", "-i", "-2.5i" };
    for (int k = 0; k < 14; k++) {
        total++;
        Complex c;
        if (Complex::parse(validIn[k], c) && c.toString() == validExp[k]) {
            cout << "PASS: parse(" << validIn[k] << ")" << endl;
            passed++;
        } else {
            cout << "FAIL: parse(" << validIn[k] << ")" << endl;
        }
    }

    // 5. parse() invalid cases (must all return false)
    string badIn[] = { "", "abc", "3+4", "2..3", "1++2i", "3+i4", "3+j4", "3ai", "3-", "+-i" };
    for (int k = 0; k < 10; k++) {
        total++;
        Complex c;
        if (!Complex::parse(badIn[k], c)) {
            cout << "PASS: rejected \"" << badIn[k] << "\"" << endl;
            passed++;
        } else {
            cout << "FAIL: wrongly accepted \"" << badIn[k] << "\"" << endl;
        }
    }

    cout << "\nResult: " << passed << " / " << total << " tests passed!" << endl;
    return 0;
}