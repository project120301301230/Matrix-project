// Tests ONLY Part 3 (print, add, subtract).
// The code above the test main is copied from matrix_group.cpp without changes.
// After you change Part 3 there, copy it here again and run this file.

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cmath>
using namespace std;

// ============ NEEDED: Complex and Matrix (Parts 1 and 2) ============

// Rounds to 4 decimals. Large numbers get fewer, because a float has only 7 digits
double round_value(double v) {
    double scale = 10000;
    while (scale > 1 && fabs(v) * scale >= 1e7) scale = scale / 10;
    return floor(v * scale + 0.5) / scale;
}

// ============ PART 1: Complex numbers ============

// The calculations use double, so that rounding errors stay small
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

// All values are stored as float: real parts in re, imaginary parts in im
class Matrix {
private:
    int rows, cols;
    vector<float> re, im;      // row 0, then row 1, then row 2 ...
public:
    Matrix() { rows = 0; cols = 0; }
    Matrix(int r, int c) {     // all zeros
        rows = r;
        cols = c;
        for (int i = 0; i < r * c; i++) {
            re.push_back(0);
            im.push_back(0);
        }
    }
    int get_rows() const { return rows; }
    int get_cols() const { return cols; }
    Complex get(int i, int j) const {
        return Complex(re[i * cols + j], im[i * cols + j]);
    }
    void set(int i, int j, Complex z) {
        re[i * cols + j] = (float)z.real();
        im[i * cols + j] = (float)z.imag();
    }
};

// ============ PART 3: Print, add, subtract ============

void print_matrix(const Matrix& A) {
    cout << "[";
    for (int i = 0; i < A.get_rows(); i++) {
        if (i > 0) cout << ";";
        for (int j = 0; j < A.get_cols(); j++) {
            if (j > 0) cout << " ";
            A.get(i, j).print();
        }
    }
    cout << "]\n";
}

Matrix add(const Matrix& A, const Matrix& B) {
    Matrix R(A.get_rows(), A.get_cols());
    for (int i = 0; i < A.get_rows(); i++)
        for (int j = 0; j < A.get_cols(); j++)
            R.set(i, j, A.get(i, j).plus(B.get(i, j)));
    return R;
}

Matrix subtract(const Matrix& A, const Matrix& B) {
    Matrix R(A.get_rows(), A.get_cols());
    for (int i = 0; i < A.get_rows(); i++)
        for (int j = 0; j < A.get_cols(); j++)
            R.set(i, j, A.get(i, j).minus(B.get(i, j)));
    return R;
}

// ============ TEST TOOLS ============

// Builds a matrix from a list of numbers, so we don't need read_matrix
Matrix make(int rows, int cols, const double values[]) {
    Matrix M(rows, cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) M.set(i, j, Complex(values[i * cols + j], 0));
    return M;
}

// Catches what print_matrix prints, and gives it back as text
string to_text(const Matrix& M) {
    ostringstream text;
    streambuf* screen = cout.rdbuf(text.rdbuf());  // cout now writes into text
    print_matrix(M);
    cout.rdbuf(screen);                            // cout writes on the screen again
    string s = text.str();
    return s.substr(0, s.length() - 1);            // without the new line at the end
}

void check(string name, string actual, string expected) {
    if (actual == expected) cout << "PASS  ";
    else cout << "FAIL  ";
    cout << name << "\n      expected: " << expected << "\n      actual:   " << actual << "\n";
}

// ============ TEST MAIN ============

int main() {
    cout.precision(15);

    double a[] = {1, 2, 3, 4}, b[] = {5, 6, 7, 8};
    Matrix A = make(2, 2, a), B = make(2, 2, b);
    check("print_matrix", to_text(A), "[1 2;3 4]");
    check("add", to_text(add(A, B)), "[6 8;10 12]");
    check("subtract", to_text(subtract(B, A)), "[4 4;4 4]");
    check("a matrix minus itself", to_text(subtract(A, A)), "[0 0;0 0]");

    // Example 1 from the project document
    double c[] = {1, -2.5, 3, 4, 5.25, 6, 7, 8, 9.12};
    double d[] = {3, 4.2, 10.2, 12, -1, 0, 67, 2, 13};
    check("add, example 1", to_text(add(make(3, 3, c), make(3, 3, d))),
          "[4 1.7 13.2;16 4.25 6;74 10 22.12]");

    // Complex numbers: [1+2i 3] and [1-2i i]
    Matrix P(1, 2), Q(1, 2);
    P.set(0, 0, Complex(1, 2));
    P.set(0, 1, Complex(3, 0));
    Q.set(0, 0, Complex(1, -2));
    Q.set(0, 1, Complex(0, 1));
    check("print complex", to_text(P), "[1+2i 3]");
    check("add complex", to_text(add(P, Q)), "[2 3+i]");
    check("subtract complex", to_text(subtract(P, Q)), "[4i 3-i]");
    return 0;
}
