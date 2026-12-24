// Matrix.h  -  shared contract for the whole team (owner: Member 2)
// Do not rename or change anything here without telling the group.
#pragma once
#include <string>
#include "Complex.h"   // Member 1
using namespace std;

const int MAX_SIZE = 100;

class Matrix {
public:
    // ----- Member 2: core (MatrixCore.cpp) -----
    Matrix();                            // empty matrix, 0 x 0
    int rows() const;
    int cols() const;
    bool setSize(int r, int c);          // false if outside 1..100; fills with zeros
    Complex get(int r, int c) const;     // indexes start at 0
    void set(int r, int c, const Complex& value);
    bool isSquare() const;
    bool sameSize(const Matrix& other) const;
    bool identity(int n);                // becomes the n x n identity
    bool parse(const string& text); // false means: print ERROR
    string toString() const;        // "[1 2;3 4]", no newline at the end

    // Rules for every function below:
    //  * return false on invalid input (main then prints ERROR)
    //  * res must NOT be the same object as *this or other

    // ----- Member 3: basic operations -----
    bool add(const Matrix& other, Matrix& res) const;
    bool sub(const Matrix& other, Matrix& res) const;
    bool multiply(const Matrix& other, Matrix& res) const;
    bool transpose(Matrix& res) const;
    bool divide(const Matrix& other, Matrix& res) const;

    // ----- Member 4: determinant -----
    bool determinant(Complex& res) const;

    // ----- Member 5: inverse -----
    bool inverse(Matrix& res) const;

    // ----- Member 6: power -----
    bool power(int exp, Matrix& res) const;

private:
    int rowCount;
    int colCount;
    Complex data[MAX_SIZE][MAX_SIZE];
};

// ----- Member 6: a plain function, not part of the class -----
bool parsePositiveInt(const string& text, int& value);
