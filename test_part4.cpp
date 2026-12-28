// Tests ONLY Part 4 (multiply, power, read_power).
// The code above the test main is copied from matrix_group.cpp without changes.
// After you change Part 4 there, copy it here again and run this file.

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

// '7' gives 7; not a digit gives -1
int digit(char c) {
    string digits = "0123456789";
    for (int i = 0; i < 10; i++)
        if (digits[i] == c) return i;
    return -1;
}

// Reads a line without the spaces at its two ends
string read_line() {
    string s;
    getline(cin, s);
    while (s.length() > 0 && s[0] == ' ') s = s.substr(1);
    while (s.length() > 0 && s[s.length() - 1] == ' ') s = s.substr(0, s.length() - 1);
    return s;
}

// Needed only to show the results (from Part 3)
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

// ============ PART 4: Multiply, power ============

// each row of A times each column of B
Matrix multiply(const Matrix& A, const Matrix& B) {
    Matrix R(A.get_rows(), B.get_cols());
    for (int i = 0; i < A.get_rows(); i++)
        for (int j = 0; j < B.get_cols(); j++) {
            Complex sum;
            for (int k = 0; k < A.get_cols(); k++)
                sum = sum.plus(A.get(i, k).times(B.get(k, j)));
            R.set(i, j, sum);
        }
    return R;
}

// A to the power x: multiply by A again and again
Matrix power(const Matrix& A, int x) {
    Matrix H = A;
    for (int i = 1; i < x; i++)
        H = multiply(H, A);
    return H;
}

// Reads the power; returns 0 if it is not a positive integer (max 9 digits)
int read_power() {
    string s = read_line();
    int x = 0, n = s.length();
    if (n > 9) return 0;
    for (int i = 0; i < n; i++) {
        if (digit(s[i]) < 0) return 0;
        x = x * 10 + digit(s[i]);
    }
    return x;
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

// Pretends that the user typed this text, then calls read_power
int typed_power(string text) {
    istringstream keyboard(text + "\n");
    streambuf* real_keyboard = cin.rdbuf(keyboard.rdbuf());   // cin now reads from text
    int x = read_power();
    cin.rdbuf(real_keyboard);                                 // back to the real keyboard
    return x;
}

void check_number(string name, int actual, int expected) {
    ostringstream a, e;
    a << actual;
    e << expected;
    check(name, a.str(), e.str());
}

// ============ TEST MAIN ============

int main() {
    cout.precision(15);

    double a[] = {1, 2, 3, 4}, b[] = {5, 6, 7, 8};
    Matrix A = make(2, 2, a), B = make(2, 2, b);
    check("multiply", to_text(multiply(A, B)), "[19 22;43 50]");

    double r[] = {1, 2, 3}, c[] = {4, 5, 6};
    check("a row times a column", to_text(multiply(make(1, 3, r), make(3, 1, c))), "[32]");

    // Example 2 from the project document
    double p[] = {1, -2.5, 4, 5.2};
    check("power 2, example 2", to_text(power(make(2, 2, p), 2)), "[-9 -15.5;24.8 17.04]");

    double u[] = {1, 1, 0, 1};
    check("power 1", to_text(power(A, 1)), "[1 2;3 4]");
    check("power 9", to_text(power(make(2, 2, u), 9)), "[1 9;0 1]");

    // Complex numbers: (1+2i) x (3+4i), and i to the power 2
    Matrix P(1, 1), Q(1, 1), I(1, 1);
    P.set(0, 0, Complex(1, 2));
    Q.set(0, 0, Complex(3, 4));
    I.set(0, 0, Complex(0, 1));
    check("multiply complex", to_text(multiply(P, Q)), "[-5+10i]");
    check("i to the power 2", to_text(power(I, 2)), "[-1]");

    // read_power gives 0 when the power is wrong
    check_number("read_power 12", typed_power("12"), 12);
    check_number("read_power -1", typed_power("-1"), 0);
    check_number("read_power 2.5", typed_power("2.5"), 0);
    check_number("read_power abc", typed_power("abc"), 0);
    return 0;
}
