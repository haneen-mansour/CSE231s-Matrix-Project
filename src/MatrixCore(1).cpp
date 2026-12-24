// MatrixCore.cpp  -  Member 2: storage, size checks, identity, parse, toString
#include "../include/Matrix.h"

// true for the characters that separate values
bool isBlank(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

Matrix::Matrix() : rowCount(0), colCount(0) {}

int Matrix::rows() const { return rowCount; }
int Matrix::cols() const { return colCount; }

bool Matrix::setSize(int r, int c) {
    if (r < 1 || r > MAX_SIZE || c < 1 || c > MAX_SIZE)
        return false;
    rowCount = r;
    colCount = c;
    for (int i = 0; i < r; i++)          // clear only the part we use
        for (int j = 0; j < c; j++)
            data[i][j] = Complex();
    return true;
}

Complex Matrix::get(int r, int c) const {
    if (r < 0 || r >= rowCount || c < 0 || c >= colCount)
        return Complex();
    return data[r][c];
}

void Matrix::set(int r, int c, const Complex& value) {
    if (r >= 0 && r < rowCount && c >= 0 && c < colCount)
        data[r][c] = value;
}

bool Matrix::isSquare() const {
    return rowCount > 0 && rowCount == colCount;
}

bool Matrix::sameSize(const Matrix& other) const {
    return rowCount == other.rowCount && colCount == other.colCount;
}

bool Matrix::identity(int n) {
    if (!setSize(n, n))                  // setSize fills with zeros
        return false;
    for (int i = 0; i < n; i++)
        data[i][i] = Complex(1, 0);      // ones on the main diagonal
    return true;
}

bool Matrix::parse(const string& text) {
    rowCount = 0;                        // stays empty if anything is wrong
    colCount = 0;

    // Skip blanks before and after the brackets
    int first = 0;
    int last = text.length() - 1;
    while (first <= last && isBlank(text[first]))
        first++;
    while (last >= first && isBlank(text[last]))
        last--;

    if (first >= last || text[first] != '[' || text[last] != ']')
        return false;

    int r = 0;                           // current row
    int c = 0;                           // current column
    int width = 0;                       // columns in the first row
    string token = "";                   // the value being collected

    for (int i = first + 1; i <= last; i++) {
        char ch = text[i];
        bool endOfRow = (ch == ';' || i == last);

        if (!endOfRow && !isBlank(ch)) {
            token += ch;                 // still inside a value
            continue;
        }

        if (token != "") {               // a value just ended
            if (r >= MAX_SIZE || c >= MAX_SIZE)
                return false;
            if (!Complex::parse(token, data[r][c]))
                return false;
            c++;
            token = "";
        }

        if (endOfRow) {
            if (c == 0)                  // empty row, e.g. [] or [1;]
                return false;
            if (r == 0)
                width = c;
            else if (c != width)         // rows of different length
                return false;
            r++;
            c = 0;
        }
    }

    rowCount = r;
    colCount = width;
    return true;
}

string Matrix::toString() const {
    string out = "[";
    for (int i = 0; i < rowCount; i++) {
        if (i > 0)
            out += ";";
        for (int j = 0; j < colCount; j++) {
            if (j > 0)
                out += " ";
            out += data[i][j].toString();
        }
    }
    out += "]";
    return out;
}
