// test_inverse.cpp - Member 5 test for Matrix::inverse()
#include <iostream>
#include <string>
#include "../include/Matrix.h"
using namespace std;

int main() {
    int passed = 0;
    int total = 0;

    Matrix m, inv;

    // 1. PDF Example: [1 -2.5;4 5.2]..........................................
    total++;
    m.parse("[1 -2.5;4 5.2]");
    if (m.inverse(inv)) {
        cout << "PASS 1: [1 -2.5;4 5.2] -> " << inv.toString() << endl;
        passed++;} 
        else {
        cout << "FAIL 1: [1 -2.5;4 5.2]" << endl;}

    // 2. 1x1 complex matrix.................................................
    total++;
    m.parse("[2+i]");
    if (m.inverse(inv)) {
        cout << "PASS 2: [2+i] -> " << inv.toString() << endl;
        passed++;} 
        else {
        cout << "FAIL 2: [2+i]" << endl;}

    // 3. 2x2 matrix with 0 on diagonal ( row swap)......................................
    total++;
    m.parse("[0 2;3 4]");
    if (m.inverse(inv)) {
        cout << "PASS 3: [0 2;3 4] -> " << inv.toString() << endl;
        passed++;} 
        else {
        cout << "FAIL 3: [0 2;3 4]" << endl;}

    // 4. 3x3 complex matrix.................................
    total++;
    m.parse("[1+i 2-i 0;3 i 1;0 2 1-i]");
    if (m.inverse(inv)) {
        cout << "PASS 4: 3x3 complex -> " << inv.toString() << endl;
        passed++;} 
        else {
        cout << "FAIL 4: 3x3 complex" << endl;}

    // 5. Singular matrix (det = 0)   return false.......................
    total++;
    m.parse("[1 2;2 4]");
    if (!m.inverse(inv)) {
        cout << "PASS 5: Singular matrix rejected" << endl;
        passed++;
    }
     else {
        cout << "FAIL 5: Singular matrix should fail" << endl;
    }

    // 6. Non-square matrix  return false............
    total++;
    m.parse("[1 2 3;4 5 6]");

    if (!m.inverse(inv)) {
        cout << "PASS 6: Non-square matrix rejected" << endl;
        passed++; } 
    

    else {
        cout << "FAIL 6: Non-square matrix should fail" << endl;
    }

    // 7. Empty matrix  return false............................
    total++;
    Matrix empty;
    if (!empty.inverse(inv)) {
        cout << "PASS 7: Empty matrix rejected" << endl;
        passed++;
    } else {
        cout << "FAIL 7: Empty matrix should fail" << endl;
    }

    // 8. 100x100 matrix test.................................
    total++;
    Matrix big;
    big.identity(100);
    big.set(0, 0, Complex(2, 0));
    big.set(50, 50, Complex(0, 1));
    if (big.inverse(inv) && inv.get(0, 0).toString() == "0.5" && inv.get(50, 50).toString() == "-i") {
        cout << "PASS 8: 100x100 complex matrix" << endl;
        passed++;
    } else {
        cout << "FAIL 8: 100x100 complex matrix" << endl;
    }

    cout << "\nResult: " << passed << " / " << total << " passed" << endl;
    return 0;
}