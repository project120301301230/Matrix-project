// Tests ONLY Part 2 (Matrix class and reading).
// The code above the test main is copied from matrix_group.cpp without changes.
// After you change Part 2 there, copy it here again and run this file.

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cmath>
using namespace std;

// ============ NEEDED: Complex (Part 1) ============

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

// ============ PART 2: Matrix class and reading ============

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

// Turns "3+2i" into a number; returns false if the text is wrong
bool parse_number(string s, Complex& z) {
    double re = 0, im = 0;
    int reals = 0, imags = 0, p = 0, n = s.length();
    while (p < n) {
        double sign = 1, value = 0, places = 1;
        int digits = 0, points = 0;

        if (s[p] == '-') sign = -1;
        if (s[p] == '+' || s[p] == '-') p++;
        else if (p > 0) return false;              // like 2i3

        for (; p < n && (s[p] == '.' || digit(s[p]) >= 0); p++) {
            if (s[p] == '.') {
                points++;
            } else {
                value = value * 10 + digit(s[p]);
                digits++;
                if (points > 0) places = places * 10;
            }
        }
        if (points > 1 || (points == 1 && digits == 0)) return false;

        if (p < n && s[p] == 'i') {
            if (digits == 0) value = 1;            // i means 1i
            im = sign * value / places;
            imags++;
            p++;
        } else {
            if (digits == 0) return false;
            re = sign * value / places;
            reals++;
        }
    }
    z = Complex(re, im);
    return reals <= 1 && imags <= 1;
}

// Reads [1 2;3 4]; returns false if the text is wrong
bool read_matrix(Matrix& M) {
    string input = read_line();
    int n = input.length();
    if (n < 2 || input[0] != '[' || input[n - 1] != ']') return false;
    input = input.substr(1, n - 2);                // remove the [ and the ]
    if (input == "" || input[input.length() - 1] == ';') return false;   // like [1 2;]

    // build the matrix in vector form
    vector< vector<Complex> > matrix;
    stringstream rowStream(input);
    string rowSegment;

    // rows are separated by ';' and the numbers in a row are separated by ' '
    while (getline(rowStream, rowSegment, ';')) {
        vector<Complex> currentRow;
        stringstream colStream(rowSegment);
        string word;

        // extract every number in this row
        while (getline(colStream, word, ' ')) {
            if (word == "") continue;              // extra space
            Complex num;
            if (!parse_number(word, num)) return false;
            currentRow.push_back(num);
        }

        // an empty row, or a row that is not as long as the first one, is an error
        if (currentRow.empty()) return false;
        if (!matrix.empty() && currentRow.size() != matrix[0].size()) return false;
        matrix.push_back(currentRow);
    }

    // calculate rows and columns from the built matrix
    int rows = matrix.size();
    int cols = matrix[0].size();
    if (rows > 100 || cols > 100) return false;

    // copy the numbers into M, which the other parts use
    M = Matrix(rows, cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) M.set(i, j, matrix[i][j]);
    return true;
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

// ============ TEST TOOLS ============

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

// Pretends that the user typed this text, calls read_matrix,
// and gives back the matrix as text, or ERROR if read_matrix refused it
string typed_matrix(string typed) {
    istringstream keyboard(typed + "\n");
    streambuf* real_keyboard = cin.rdbuf(keyboard.rdbuf());   // cin now reads from typed
    Matrix M;
    bool ok = read_matrix(M);
    cin.rdbuf(real_keyboard);                                 // back to the real keyboard
    if (!ok) return "ERROR";
    return to_text(M);
}

string yes_no(bool value) {
    if (value) return "yes";
    return "no";
}

// ============ TEST MAIN ============

int main() {
    cout.precision(15);

    // the Matrix class
    Matrix M(2, 3);
    check("new matrix is full of zeros", to_text(M), "[0 0 0;0 0 0]");
    check("rows and columns", yes_no(M.get_rows() == 2 && M.get_cols() == 3), "yes");
    M.set(1, 2, Complex(5, 0));
    check("set", to_text(M), "[0 0 0;0 0 5]");
    check("get", yes_no(M.get(1, 2).real() == 5), "yes");

    // digit
    check("digit of 7 is 7", yes_no(digit('7') == 7), "yes");
    check("digit of x is -1", yes_no(digit('x') == -1), "yes");

    // correct matrices
    check("matrix from the project document", typed_matrix("[10 2.13 3;-5 0 4;16.5 1 8]"),
          "[10 2.13 3;-5 0 4;16.5 1 8]");
    check("complex numbers", typed_matrix("[1+2i -i;3.5 2i]"), "[1+2i -i;3.5 2i]");
    check("spaces at the ends", typed_matrix("  [1 2;3 4]  "), "[1 2;3 4]");

    // wrong matrices
    check("rows of different length", typed_matrix("[1 -2.5 10;4 5.2]"), "ERROR");
    check("missing bracket", typed_matrix("[1 2;3 4"), "ERROR");
    check("letters", typed_matrix("[1 abc]"), "ERROR");
    check("two points in one number", typed_matrix("[1.2.3]"), "ERROR");
    check("empty row", typed_matrix("[1 2;]"), "ERROR");
    check("empty matrix", typed_matrix("[]"), "ERROR");
    return 0;
}
