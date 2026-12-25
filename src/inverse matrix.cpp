// MatrixInverse.cpp - Member 5: inverse
#include "../include/Matrix.h"

bool Matrix::inverse(Matrix& res) const {
    // 1. Check if matrix is square and not empty
    if (!isSquare() || rows() == 0) {
        return false;}

    int n = rows();

    // Use static arrays so 100x100 doesn't cause stack overflow...................................
    static Complex left[MAX_SIZE][MAX_SIZE];
    static Complex right[MAX_SIZE][MAX_SIZE];

    // 2. Copy matrix to left, put identity matrix in right.........................
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            left[i][j] = get(i, j);

            if (i == j) {
                right[i][j] = Complex(1, 0);
            } else {
                right[i][j] = Complex(0, 0); }
     }
    }

    // 3. Gauss-Jordan elimination....................
    for (int col = 0; col < n; col++) {

        // Find the row with the biggest value in this column................
        int pivotRow = col;
        float maxVal = left[col][col].abs();

        for (int r = col + 1; r < n; r++) {
            if (left[r][col].abs() > maxVal) {
                maxVal = left[r][col].abs();
                pivotRow = r;}
    }

        // If the biggest value is zero, the matrix has no inverse...................
        if (left[pivotRow][col].isZero()) {
            return false;
        }

        // Swap rows in both left and right if needed......................
        if (pivotRow != col) {
            for (int k = 0; k < n; k++) {
                Complex temp = left[col][k];
                left[col][k] = left[pivotRow][k];
                left[pivotRow][k] = temp;

                temp = right[col][k];
                right[col][k] = right[pivotRow][k];
                right[pivotRow][k] = temp;}
     }

        // Divide the whole pivot row by the pivot to make diagonal = 1...................
        Complex pivot = left[col][col];
        for (int k = 0; k < n; k++) {
            left[col][k] = left[col][k] / pivot;
            right[col][k] = right[col][k] / pivot;}

        //  all other rows in this column equal to 0....................
     for (int row = 0; row < n; row++) {
            if (row != col) {
                Complex factor = left[row][col];

                for (int k = 0; k < n; k++) {
                    left[row][k] = left[row][k] - factor * left[col][k];
                    right[row][k] = right[row][k] - factor * right[col][k];}
          }
      }
    }

    // 4. Put the final result right inside res.............
    res.setSize(n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            res.set(i, j, right[i][j]);
        }
    }

    return true;

}