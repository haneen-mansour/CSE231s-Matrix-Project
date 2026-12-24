// MatrixDeterminant.cpp  -  Member 4: determinant
#include "../include/Matrix.h"

// Exchanges two numbers (with real and imaginary parts).
// void returns nothing,and & pass by refrence so the values change
void swapNumbers(Complex &x, Complex &y)
{
    Complex temp = x;
    x = y;
    y = temp;
}

// Idea: make everything below the diagonal zero,
// then multiply the numbers on the diagonal.
bool Matrix::determinant(Complex &res) const
{
    // checking if the matrix is square and not empty
    if (!isSquare() || rows() == 0)
        return false;

    int n = rows();

    // work on a copy, so the original data is not ruined
    static Complex copy[MAX_SIZE][MAX_SIZE];

    for (int row = 0; row < n; row++)
    {
        for (int col = 0; col < n; col++)
        {
            copy[row][col] = get(row, col);
        }
    }

    int sign = 1; // changes every time we swap rows

    for (int col = 0; col < n; col++)
    {
        // if the diagonal number is zero, we look below for one that is not zero
        int pivotRow = col;
        while (pivotRow < n && copy[pivotRow][col].isZero())
            pivotRow++;

        // if all are zero then the determinant is 0
        if (pivotRow == n)
        {
            res = Complex(0, 0);
            return true;
        }

        /* if the diagonal number is zero we swap it with a
        row that doesnt have it equal zero and flip the
        sign so that the determinant value stays correct*/
        if (pivotRow != col)
        {
            for (int k = 0; k < n; k++)
                swapNumbers(copy[pivotRow][k], copy[col][k]);

            sign = -sign;
        }

        Complex pivot = copy[col][col];

        // making the numbers under the pivot zero
        for (int row = col + 1; row < n; row++)
        {
            Complex factor = copy[row][col] / pivot;

            for (int k = col; k < n; k++)
                copy[row][k] = copy[row][k] - factor * copy[col][k];
        }
    }

    // multiplying the numbers on the diagonal to get the determinant
    Complex answer(sign, 0);
    for (int i = 0; i < n; i++)
        answer = answer * copy[i][i];

    res = answer;
    return true;
}
