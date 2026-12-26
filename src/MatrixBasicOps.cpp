#include "../include/Matrix.h"

bool Matrix::add(const Matrix& other, Matrix& res) const {
    if (&res == this || &res == &other) return false;
    if (!sameSize(other)) return false;
    res.setSize(rowCount, colCount);
    for (int r = 0; r < rowCount; ++r) {
        for (int c = 0; c < colCount; ++c) {
            res.set(r, c, get(r, c) + other.get(r, c));
        }
    }
    return true;
}

bool Matrix::sub(const Matrix& other, Matrix& res) const {
    if (&res == this || &res == &other) return false;
    if (!sameSize(other)) return false;
    res.setSize(rowCount, colCount);
    for (int r = 0; r < rowCount; ++r) {
        for (int c = 0; c < colCount; ++c) {
            res.set(r, c, get(r, c) - other.get(r, c));
        }
    }
    return true;
}

bool Matrix::multiply(const Matrix& other, Matrix& res) const {
    if (&res == this || &res == &other) return false;
    if (colCount != other.rowCount) return false;

    Matrix temp;
    temp.setSize(rowCount, other.colCount);

    for (int r = 0; r < rowCount; ++r) {
        for (int c = 0; c < other.colCount; ++c) {
            Complex sum(0.0f, 0.0f);
            for (int k = 0; k < colCount; ++k) {
                sum = sum + (get(r, k) * other.get(k, c));
            }
            temp.set(r, c, sum);
        }
    }

    res = temp;
    return true;
}

bool Matrix::transpose(Matrix& res) const {
    if (&res == this) return false;

    Matrix temp;
    temp.setSize(colCount, rowCount);
    for (int r = 0; r < rowCount; ++r) {
        for (int c = 0; c < colCount; ++c) {
            temp.set(c, r, get(r, c));
        }
    }
    res = temp;
    return true;
}

bool Matrix::divide(const Matrix& other, Matrix& res) const {
    if (&res == this || &res == &other) return false;
    if (!other.isSquare() || colCount != other.rowCount) return false;

    Matrix inv;
    if (!other.inverse(inv)) return false;

    return multiply(inv, res);
}