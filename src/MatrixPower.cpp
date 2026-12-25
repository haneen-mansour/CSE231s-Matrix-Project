#include "../include/Complex.h"
#include "../include/Matrix.h"
#include <cctype>
#include <climits>
using namespace std;
static Matrix selfMultiply(const Matrix& A, const Matrix& B) {
	int n = A.rows();
	Matrix out;
	out.identity(n);
	for (int i = 0; i < n; ++i) { //rows of first
		for (int j = 0; j < n; ++j) { //columns of second
			Complex sum;
			for (int k = 0; k < n; ++k) { //from the mathematical rule. k is rows of second and columns of first, which must be equal for any multiplication.
				sum = sum + (A.get(i, k) * B.get(k, j));
			}
			out.set(i, j, sum);
		}
	}
	return out;
}
bool Matrix::power(int exp, Matrix& res) const { 
	if (&res == this || !isSquare() || !(exp >= 0)) { //rules for exp, matrix must be square, and res can never be this.
		return false;
	}
	int n = rowCount;
		if (!res.identity(n)) { //checks validity and if it can be supported
			return false;
		}
	if (exp == 0) {
		return true; //identity function in case of 0 exponent
	}
	Matrix base = *this;
		while (exp != 0) {
			if (exp % 2 == 1) {
				res = selfMultiply(res, base); //for odd powers
			}
			exp /= 2;
			if (exp != 0) {
				base = selfMultiply(base, base); //for even powers
			}
		}
	return true;
}

bool parsePositiveInt(const string& text, int& value) {
	size_t start = text.find_first_not_of(" \t\n\r"); //it ignores spaces and tabs and returns the index of the first character
	if (start == string::npos) { //not found, meaning it only has spaces
		return false;
	}
	size_t end = text.find_last_not_of(" \t\n\r"); //repsonsible for returning the index of the last character

	if (text[start] == '+') {
		++start;
		if (start > end) {
			return false; // Just "+" with no digits. No "-" is allowed.
		}
	}

	long long acc = 0; //to detect overflow
	for (size_t i = start; i <= end; ++i) {
		unsigned char ch = static_cast<unsigned char>(text[i]); //to prevent undefined behaviour
		if (!isdigit(ch)) { //checks if it's a digit from 0 to 9
			return false;
		}
		acc = acc * 10 + (ch - '0'); //responsible for adding new digits
		if (acc > INT_MAX) {
			return false; //to prevent overflow if number is greater than the greatest int
		}
	}

	value = static_cast<int>(acc); //saves validaed number
	return true;
}
