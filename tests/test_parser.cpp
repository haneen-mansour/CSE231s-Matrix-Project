// test_parser.cpp - Member 2 test for the Matrix core
#include "../include/Matrix.h"
#include <iostream>
using namespace std;

int fails = 0;
int total = 0;

void check(bool ok, const string& name) {
    total++;
    if (!ok) {
        fails++;
        cout << "FAIL " << name << "\n";
    }
}

// s repeated n times with sep between the copies
string rep(const string& s, const string& sep, int n) {
    string out = s;
    for (int i = 1; i < n; i++)
        out += sep + s;
    return out;
}

int main() {
    Matrix m;
    Matrix b;

    string good[6] = {"[10 2.13 3;-5 0 4;16.5 1 8]", "[1 -2.5 3;4 5.25 6;7 8 9.12]",
                      "[5]", "[1 2 3]", "[1;2;3]", "[3+2i -i;2.5i 0]"};
    for (int i = 0; i < 6; i++)
        check(m.parse(good[i]) && m.toString() == good[i], good[i]);
    check(m.parse("  [ 1   2 ; 3 4 ]\r") && m.toString() == "[1 2;3 4]", "extra blanks");

    string bad[27] = {"", " ", "[", "]", "[]", "[ ]", "1 2;3 4", "[1 2", "1 2]",
                      "[1 -2.5 10;4 5.2]", "[1;]", "[;1]", "[1;;2]", "[1 a]", "[1,2]",
                      "[1 2]x", "x[1 2]", "[[1 2]]", "[1 2][3 4]", "[1 2;3 4;]",
                      "[3 + 2i]", "[1+ 2i]", "[2..3]", "[3+4 1]", "[inf]", "[nan]", "[1e50]"};
    for (int i = 0; i < 27; i++)
        check(!m.parse(bad[i]) && m.rows() == 0 && m.cols() == 0, "reject " + bad[i]);

    string full = "[" + rep(rep("1", " ", 100), ";", 100) + "]";
    check(m.parse(full) && m.rows() == 100 && m.cols() == 100 && m.toString() == full, "100x100");
    check(!m.parse("[" + rep("1", " ", 101) + "]"), "101 columns");
    check(!m.parse("[" + rep("1", ";", 101) + "]"), "101 rows");

    check(m.identity(3) && m.toString() == "[1 0 0;0 1 0;0 0 1]", "identity");
    check(!m.identity(0) && !m.identity(101), "identity bounds");
    check(!m.setSize(0, 1) && !m.setSize(1, 101) && m.setSize(2, 3), "setSize");
    check(m.toString() == "[0 0 0;0 0 0]" && !m.isSquare(), "zeros");
    m.set(1, 2, Complex(7, 0));
    m.set(5, 5, Complex(9, 0));
    check(m.toString() == "[0 0 0;0 0 7]", "set");
    b.setSize(2, 3);
    check(m.sameSize(b), "sameSize");
    b.setSize(3, 2);
    check(!m.sameSize(b), "different size");

    cout << total - fails << "/" << total << " passed\n";
    return 0;
}
