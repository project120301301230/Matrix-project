// Tests Part 6 (too_large and calculate).
// Part 6 calls all the other parts, so the whole program is copied here from
// matrix_group.cpp without changes. Only its main is replaced by the test main below.

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cmath>
using namespace std;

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

// ============ PART 6: Divide and main ============

// True if a value is too large to store (infinity)
bool too_large(const Matrix& A) {
    for (int i = 0; i < A.get_rows(); i++)
        for (int j = 0; j < A.get_cols(); j++)
            if (!(A.get(i, j).size() < 1e308)) return true;
    return false;
}

// Reads the input and prints the result; returns false if anything is wrong
bool calculate() {
    Matrix A, B, R;
    if (!read_matrix(A)) return false;
    string op = read_line();
    if (op == "+" || op == "-" || op == "*" || op == "/")
        if (!read_matrix(B)) return false;

    bool square = A.get_rows() == A.get_cols();
    bool same = A.get_rows() == B.get_rows() && A.get_cols() == B.get_cols();
    bool can_multiply = A.get_cols() == B.get_rows();

    if (op == "+" && same) {
        R = add(A, B);
    } else if (op == "-" && same) {
        R = subtract(A, B);
    } else if (op == "*" && can_multiply) {
        R = multiply(A, B);
    } else if (op == "/" && can_multiply && B.get_rows() == B.get_cols()) {
        Matrix inv;
        if (inverse(B, inv).size() == 0) return false;
        R = multiply(A, inv);                      // A / B = A x inverse of B
    } else if (op == "^" && square) {
        int x = read_power();
        if (x == 0) return false;
        R = power(A, x);
    } else if (op == "T") {
        R = transpose(A);
    } else if (op == "I" && square) {
        if (inverse(A, R).size() == 0) return false;
    } else if (op == "D" && square) {
        Complex det = inverse(A, R);
        if (!(det.size() < 1e308)) return false;   // too large to store
        det.print();                               // one number, no brackets
        cout << "\n";
        return true;
    } else {
        return false;                              // wrong operator or sizes
    }
    if (too_large(R)) return false;
    print_matrix(R);
    return true;
}

// ============ TEST TOOLS ============

// Pretends that the user typed this text, runs the program once,
// and gives back what it would show on the screen
string run(string typed) {
    istringstream keyboard(typed);
    ostringstream text;
    streambuf* real_keyboard = cin.rdbuf(keyboard.rdbuf());   // cin now reads from typed
    streambuf* screen = cout.rdbuf(text.rdbuf());             // cout now writes into text
    cin.clear();                                              // forget the end of the last text
    if (!calculate()) cout << "ERROR\n";                      // the same line as in the real main
    cin.rdbuf(real_keyboard);
    cout.rdbuf(screen);
    string s = text.str();
    return s.substr(0, s.length() - 1);                       // without the new line at the end
}

void check(string name, string actual, string expected) {
    if (actual == expected) cout << "PASS  ";
    else cout << "FAIL  ";
    cout << name << "\n      expected: " << expected << "\n      actual:   " << actual << "\n";
}

// ============ TEST MAIN ============

int main() {
    cout.precision(15);

    // calculate must call the right function for every operator
    check("+", run("[1 2;3 4]\n+\n[5 6;7 8]\n"), "[6 8;10 12]");
    check("-", run("[5 6;7 8]\n-\n[1 2;3 4]\n"), "[4 4;4 4]");
    check("*", run("[1 2;3 4]\n*\n[5 6;7 8]\n"), "[19 22;43 50]");
    check("^", run("[1 -2.5;4 5.2]\n^\n2\n"), "[-9 -15.5;24.8 17.04]");
    check("T", run("[1 -2.5;4 5.2]\nT\n"), "[1 4;-2.5 5.2]");
    check("D", run("[1 -2.5;4 5.2]\nD\n"), "15.2");
    check("I", run("[1 -2.5;4 5.2]\nI\n"), "[0.3421 0.1645;-0.2632 0.0658]");

    // divide is done inside calculate: A x inverse of B
    check("/", run("[2 1;4 4]\n/\n[2 0;0 4]\n"), "[1 0.25;2 1]");
    check("/ complex", run("[-5+10i]\n/\n[3+4i]\n"), "[1+2i]");

    // calculate must refuse wrong input
    check("wrong text", run("[1 -2.5 10;4 5.2]\n"), "ERROR");
    check("+ with different sizes", run("[1 2]\n+\n[1 2 3]\n"), "ERROR");
    check("* with sizes that do not fit", run("[1 2 3]\n*\n[1 2 3]\n"), "ERROR");
    check("D of a matrix that is not square", run("[1 2 3;4 5 6]\nD\n"), "ERROR");
    check("/ by a matrix with no inverse", run("[1 2;3 4]\n/\n[1 2;2 4]\n"), "ERROR");
    check("wrong power", run("[1 2;3 4]\n^\n-1\n"), "ERROR");
    check("unknown operator", run("[1 2;3 4]\n?\n"), "ERROR");

    // too_large: 10 to the power 400 cannot be stored
    check("too large", run("[10]\n^\n400\n"), "ERROR");
    return 0;
}
