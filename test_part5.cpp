// Tests ONLY Part 5 (transpose, determinant, inverse).
// The code above the test main is copied from matrix_group.cpp without changes.
// After you change Part 5 there, copy it here again and run this file.

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cmath>
using namespace std;

// ============ NEEDED: Complex and Matrix (Parts 1 and 2) ============

const double SMALL = 1e-6;     // float is accurate to about 7 digits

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

// ============ PART 5: Transpose, determinant and inverse ============

Matrix transpose(const Matrix& A) {
    Matrix R(A.get_cols(), A.get_rows());
    for (int i = 0; i < A.get_rows(); i++)
        for (int j = 0; j < A.get_cols(); j++) R.set(j, i, A.get(i, j));
    return R;
}

typedef vector< vector<Complex> > Grid;   // rows of numbers, used while calculating

// Row steps turn A into the identity; the same steps turn R into the inverse.
// Returns the determinant (0 means there is no inverse).
Complex inverse(const Matrix& M, Matrix& result) {
    int n = M.get_rows();
    Complex det(1, 0);
    Grid A(n, vector<Complex>(n)), R(n, vector<Complex>(n));
    vector<double> largest(n, 0.0);                // largest number in each row of M
    for (int i = 0; i < n; i++) {
        R[i][i] = Complex(1, 0);
        for (int j = 0; j < n; j++) {
            A[i][j] = M.get(i, j);
            if (A[i][j].size() > largest[i]) largest[i] = A[i][j].size();
        }
    }

    for (int c = 0; c < n; c++) {
        // 1. bring the row with the largest number in column c up to row c
        int best = c;
        for (int i = c + 1; i < n; i++)
            if (A[i][c].size() > A[best][c].size()) best = i;
        // this small compared to its row is only a rounding error, so it is 0
        if (A[best][c].size() <= SMALL * largest[best]) return Complex(0, 0);
        if (best != c) {
            swap(A[c], A[best]);
            swap(R[c], R[best]);
            swap(largest[c], largest[best]);
            det = det.times(Complex(-1, 0));       // a swap changes the sign
        }
        // 2. divide row c, so the diagonal becomes 1
        Complex d = A[c][c];
        det = det.times(d);
        for (int j = 0; j < n; j++) {
            A[c][j] = A[c][j].over(d);
            R[c][j] = R[c][j].over(d);
        }
        // 3. subtract row c from the other rows, so column c becomes 0
        for (int i = 0; i < n; i++) {
            Complex f = A[i][c];
            for (int j = 0; j < n && i != c; j++) {
                A[i][j] = A[i][j].minus(f.times(A[c][j]));
                R[i][j] = R[i][j].minus(f.times(R[c][j]));
            }
        }
    }

    result = Matrix(n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) result.set(i, j, R[i][j]);
    return det;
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

// Catches what print shows for one number, and gives it back as text
string number_text(const Complex& z) {
    ostringstream text;
    streambuf* screen = cout.rdbuf(text.rdbuf());
    z.print();
    cout.rdbuf(screen);
    return text.str();
}

// ============ TEST MAIN ============

int main() {
    cout.precision(15);
    Matrix R;

    // transpose
    double t[] = {1, 2, 3, 4, 5, 6};
    check("transpose", to_text(transpose(make(2, 3, t))), "[1 4;2 5;3 6]");

    // determinant and inverse, examples 3, 4 and 5 from the project document
    double a[] = {1, -2.5, 4, 5.2};
    Matrix A = make(2, 2, a);
    check("transpose, example 3", to_text(transpose(A)), "[1 4;-2.5 5.2]");
    check("determinant, example 4", number_text(inverse(A, R)), "15.2");
    check("inverse, example 5", to_text(R), "[0.3421 0.1645;-0.2632 0.0658]");

    // here the rows must be swapped
    double b[] = {2, 1, 4, 4};
    check("determinant with a swap", number_text(inverse(make(2, 2, b), R)), "4");
    check("inverse with a swap", to_text(R), "[1 -0.25;-1 0.5]");

    // the determinant is 0, so there is no inverse
    double c[] = {1, 2, 2, 4};
    check("determinant 0", number_text(inverse(make(2, 2, c), R)), "0");

    // complex numbers: [2i 0;0 1+i]
    Matrix P(2, 2);
    P.set(0, 0, Complex(0, 2));
    P.set(1, 1, Complex(1, 1));
    check("complex determinant", number_text(inverse(P, R)), "-2+2i");
    check("complex inverse", to_text(R), "[-0.5i 0;0 0.5-0.5i]");
    return 0;
}
