// Test main for Part 1: the Complex class and round_value

#include <iostream>
#include <cmath>
using namespace std;

// Rounds to 4 decimals. Large numbers get fewer, because a float has only 7 digits
double round_value(double v) {
    double scale = 10000;
    while (scale > 1 && fabs(v) * scale >= 1e7) scale = scale / 10;
    return floor(v * scale + 0.5) / scale;
}

class Complex {
private:
    double re, im;
public:
    Complex() { re = 0; im = 0; }
    Complex(double r, double i) { re = r; im = i; }

    Complex plus(const Complex& b) const  { return Complex(re + b.re, im + b.im); }
    Complex minus(const Complex& b) const { return Complex(re - b.re, im - b.im); }
    Complex times(const Complex& b) const {
        return Complex(re * b.re - im * b.im, re * b.im + im * b.re);
    }
    Complex over(const Complex& b) const {
        double d = b.re * b.re + b.im * b.im;
        return Complex((re * b.re + im * b.im) / d, (im * b.re - re * b.im) / d);
    }
    double real() const { return re; }
    double imag() const { return im; }
    double size() const { return hypot(re, im); }   // sqrt(re*re + im*im)

    // Prints 3   -2.5   4i   -i   3+2i, with at most 4 decimals
    void print() const {
        double r = round_value(re), m = round_value(im);
        if (r != 0 || m == 0) cout << r + 0.0;
        if (m != 0) {
            if (r != 0 && m > 0) cout << "+";
            if (m == -1) cout << "-";
            else if (m != 1) cout << m;
            cout << "i";
        }
    }
};

int main() {
    Complex a(3, 4);
    Complex b(1, 4);

    cout << "A = ";
    a.print();

    cout << "\nB = ";
    b.print();

    cout << "\n\nAddition: ";
    a.plus(b).print();

    cout << "\nSubtraction: ";
    a.minus(b).print();

    cout << "\nMultiplication: ";
    a.times(b).print();

    cout << "\nDivision: ";
    a.over(b).print();

    cout << "\n\nReal part of A: " << a.real();
    cout << "\nImaginary part of A: " << a.imag();
    cout << "\nMagnitude of A: " << a.size();

    cout << endl;

    return 0;
}
