#include "../include/Complex.h"
#include <sstream>
#include <cmath>
using namespace std;
 
Complex::Complex(float r, float i) : real(r), imag(i) {}

float Complex::getReal() const {
    return real;
}

float Complex::getImag() const {
    return imag;
}

Complex Complex::operator+(const Complex& other) const {
    return Complex(real + other.real, imag + other.imag);
}
Complex Complex::operator-(const Complex& other) const {
    return Complex(real - other.real, imag - other.imag);
}
Complex Complex::operator*(const Complex& other) const {
    return Complex(real * other.real - imag * other.imag, real * other.imag + imag * other.real);
}
Complex Complex::operator/(const Complex& other) const {
    float denominator = other.real * other.real + other.imag * other.imag;
    if (fabs(denominator) < 1e-12f) return Complex(0, 0);
    return Complex((real * other.real + imag * other.imag) / denominator, (imag * other.real - real * other.imag) / denominator);
}

std::ostream& operator<<(std::ostream& os, const Complex& c) {
    os << c.toString();
    return os;
}

float Complex::abs() const {
    return sqrt(real * real + imag * imag);
}

bool Complex::isZero(float eps) const {
    return abs() < eps;
}

// (Complex conversion to String)
string Complex::toString() const {
    float r = (fabs(real) < 1e4f) ? round(real * 10000.0f) / 10000.0f : real; // round decimals to 4 d.p. (matches PDF Ex. 5)
    float i = (fabs(imag) < 1e4f) ? round(imag * 10000.0f) / 10000.0f : imag;
    if (fabs(r) < 1e-5f) r = 0.0f; // clearing floating point errors & -0
    if (fabs(i) < 1e-5f) i = 0.0f;
    ostringstream ss;

    if (i == 0.0f) {
        ss << r; // Case 1:Pure real (or 0)
    }
    else if (r == 0.0f) { // Case 2:Pure imaginary
        if (i == 1.0f) {
            ss << "i";
        } else if (i == -1.0f) {
            ss << "-i";
        } else {
            ss << i << "i";
        }
    }
    else { // Case 3:Both real and imaginary
        ss << r;
        if (i > 0.0f) {
            ss << "+";
        } else {
            ss << "-";
        }

        float absIm = fabs(i);
        if (absIm == 1.0f) {
            ss << "i";
        } else {
            ss << absIm << "i";
        }
    }

    return ss.str();
}

// (String conversion to Complex)
 bool Complex::parse(const string& token, Complex& out) {
    if (token == "") return false; //checks for empty string

    string s= token;
    bool hasI = false;
    if (s[s.length() - 1] == 'i' || s[s.length() - 1] == 'j'){
        hasI = true;
        s = s.substr(0, s.length() - 1); //removes the 'i or 'j' character from the end of the string

        if (s == "" || s[s.length() - 1] == '+' || s[s.length() - 1] == '-') //appends "1" when needed
            s += "1";
    }

    stringstream ss(s); 
    float first, second; //inputs float values for real (stops when it sees any non-numeric character)
    if (!(ss >> first)) return false;

    if (ss.peek() == EOF) {
        if (hasI) out = Complex(0, first);   
        else      out = Complex(first, 0);   
        return true;
    }
    if (!hasI || (ss.peek() != '+' && ss.peek() != '-')) return false;
    if (!(ss >> second)) return false;
    if (ss.peek() != EOF) return false;    

    out = Complex(first, second);       
    return true;
}
