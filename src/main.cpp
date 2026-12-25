#include "../include/Complex.h"
#include "../include/Matrix.h"
#include <iostream>
#include <string>
using namespace std;
int main() {
	string input;
	string op;

	if (!getline(cin, input)) {
		cout << "ERROR" << endl;
		return 0;
	}
	Matrix A, B, res;
	if (!A.parse(input)) {
		cout << "ERROR" << endl;
		return 0;
	}
	if (!getline(cin, op)) {
		cout << "ERROR" << endl;
		return 0;
	}
	// Trim surrounding spaces / tabs / Windows '\r' from operator line
	size_t opStart = op.find_first_not_of(" \t\r\n");
	if (opStart == string::npos) {
		cout << "ERROR" << endl;
		return 0;
	}
	size_t opEnd = op.find_last_not_of(" \t\r\n");
	op = op.substr(opStart, opEnd - opStart + 1);
		bool success = false;
		bool isPower = (op == "^");
		bool isDeterminant = (op == "D");
		bool isInverse = (op == "I");
		bool isTranspose = (op == "T");
		bool isAdd = (op == "+");
		bool isSubtract = (op == "-");
		bool isMultiply = (op == "*");
		bool isDivide = (op == "/");
		bool isValidOp = isPower || isDeterminant || isInverse || isTranspose || isAdd || isSubtract || isMultiply || isDivide;
		bool isUnaryOp = isPower || isDeterminant || isInverse || isTranspose;
		bool isBinaryOp = isAdd || isSubtract || isMultiply || isDivide;
		if (!isValidOp) {
			cout << "ERROR" << endl;
			return 0;
		}
		if (isUnaryOp) {
			if (isPower) {
				int exp;
				if (!getline(cin, input) || !parsePositiveInt(input, exp)) {
					cout << "ERROR" << endl;
					return 0;
				}
				success = A.power(exp, res);
			}
			else if (isDeterminant) {
				Complex det;
				success = A.determinant(det);
				if (!success) {
					cout << "ERROR" << endl;
					return 0;
				}
				cout << det.toString() << endl;
				return 0;
			}
			else if (isInverse) {
				success = A.inverse(res);
			}
			else if (isTranspose) {
				success = A.transpose(res);
			}
		}
		else if (isBinaryOp) {
			if (!getline(cin, input)) {
				cout << "ERROR" << endl;
				return 0;
			}
			if (!B.parse(input)) {
				cout << "ERROR" << endl;
				return 0;
			}
			if (isAdd) {
				success = A.add(B, res);
			}
			else if (isSubtract) {
				success = A.sub(B, res);
			}
			else if (isMultiply) {
				success = A.multiply(B, res);
			}
			else if (isDivide) {
				success = A.divide(B, res);
			}
		}
		if (!success) {
			cout << "ERROR" << endl;
			return 0;
		}
		cout << res.toString() << endl;
		return 0;
}
