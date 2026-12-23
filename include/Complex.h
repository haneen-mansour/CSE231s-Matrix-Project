#ifndef complex_H
#define complex_H

#include <string>
#include <ostream>

class Complex{
    private:
        float real;
        float imag;

    public:
        Complex(float r=0.0f, float i=0.0f);

        float getReal() const;
        float getImag() const;

        Complex operator+(const Complex& other) const;
        Complex operator-(const Complex& other) const;
        Complex operator*(const Complex& other) const;
        Complex operator/(const Complex& other) const;

        float abs() const;
        bool isZero(float eps=1e-5f) const;
        std::string toString() const;

        static bool parse(const std::string& token, Complex& out);


};
std::ostream& operator<<(std::ostream& os, const Complex& c);
#endif 