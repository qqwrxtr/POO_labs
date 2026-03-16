#include <iostream>
#include <cstring>
using namespace std;

class Matrix {
    double* data;
    int rows;
    int cols;
    int errorCode; // 0 - ok, 1 - memorie insuficienta, 2 - dimensiuni diferite, 3 - index invalid

public:
    // constructor implicit
    Matrix();
    // constructor cu un parametru - matrice patrata
    Matrix(int n);
    // constructor cu doi parametri - matrice dreptunghiulara
    Matrix(int r, int c);
    // constructor de copiere
    Matrix(const Matrix& other);
    // destructor
    ~Matrix();

    // functii de acces
    double getElement(int i, int j);
    void setElement(int i, int j, double val);
    int getRows() { return rows; }
    int getCols() { return cols; }
    int getError() { return errorCode; }

    // operatii
    Matrix add(const Matrix& other);
    Matrix subtract(const Matrix& other);
    Matrix multiply(double scalar);

    // afisare
    void print();
};

// constructor implicit
Matrix::Matrix() {
    rows = 0;
    cols = 0;
    data = NULL;
    errorCode = 0;
}

// constructor cu un parametru (matrice patrata n x n)
Matrix::Matrix(int n) {
    rows = n;
    cols = n;
    errorCode = 0;
    data = new double[rows * cols];
    if (!data) {
        errorCode = 1;
        rows = 0;
        cols = 0;
        return;
    }
    for (int i = 0; i < rows * cols; i++)
        data[i] = 0;
}

// constructor cu doi parametri (matrice r x c)
Matrix::Matrix(int r, int c) {
    rows = r;
    cols = c;
    errorCode = 0;
    data = new double[rows * cols];
    if (!data) {
        errorCode = 1;
        rows = 0;
        cols = 0;
        return;
    }
    for (int i = 0; i < rows * cols; i++)
        data[i] = 0;
}

// constructor de copiere
Matrix::Matrix(const Matrix& other) {
    rows = other.rows;
    cols = other.cols;
    errorCode = other.errorCode;
    if (rows * cols > 0) {
        data = new double[rows * cols];
        if (!data) {
            errorCode = 1;
            rows = 0;
            cols = 0;
            return;
        }
        for (int i = 0; i < rows * cols; i++)
            data[i] = other.data[i];
    } else {
        data = NULL;
    }
}

// destructor
Matrix::~Matrix() {
    if (data != NULL)
        delete[] data;
}

double Matrix::getElement(int i, int j) {
    if (i < 0 || i >= rows || j < 0 || j >= cols) {
        errorCode = 3;
        return 0;
    }
    return data[i * cols + j];
}

void Matrix::setElement(int i, int j, double val) {
    if (i < 0 || i >= rows || j < 0 || j >= cols) {
        errorCode = 3;
        return;
    }
    data[i * cols + j] = val;
}

Matrix Matrix::add(const Matrix& other) {
    if (rows != other.rows || cols != other.cols) {
        Matrix result;
        result.errorCode = 2;
        return result;
    }
    Matrix result(rows, cols);
    for (int i = 0; i < rows * cols; i++)
        result.data[i] = data[i] + other.data[i];
    return result;
}

Matrix Matrix::subtract(const Matrix& other) {
    if (rows != other.rows || cols != other.cols) {
        Matrix result;
        result.errorCode = 2;
        return result;
    }
    Matrix result(rows, cols);
    for (int i = 0; i < rows * cols; i++)
        result.data[i] = data[i] - other.data[i];
    return result;
}

Matrix Matrix::multiply(double scalar) {
    Matrix result(rows, cols);
    for (int i = 0; i < rows * cols; i++)
        result.data[i] = data[i] * scalar;
    return result;
}

void Matrix::print() {
    if (errorCode != 0) {
        cout << "Eroare! Cod: " << errorCode << endl;
        return;
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << data[i * cols + j] << "\t";
        }
        cout << endl;
    }
}

int main() {
    // testarea constructorului implicit
    cout << "=== Constructor implicit ===" << endl;
    Matrix m1;
    cout << "Rows: " << m1.getRows() << ", Cols: " << m1.getCols() << endl;

    // testarea constructorului cu un parametru (matrice patrata 3x3)
    cout << "\n=== Constructor cu un parametru (3x3) ===" << endl;
    Matrix m2(3);
    m2.setElement(0, 0, 1.5);
    m2.setElement(0, 1, 2.0);
    m2.setElement(0, 2, 3.0);
    m2.setElement(1, 0, 4.0);
    m2.setElement(1, 1, 5.5);
    m2.setElement(1, 2, 6.0);
    m2.setElement(2, 0, 7.0);
    m2.setElement(2, 1, 8.0);
    m2.setElement(2, 2, 9.5);
    cout << "Matricea m2:" << endl;
    m2.print();

    // testarea constructorului cu doi parametri (matrice 2x4)
    cout << "\n=== Constructor cu doi parametri (2x4) ===" << endl;
    Matrix m3(2, 4);
    m3.setElement(0, 0, 1.0);
    m3.setElement(0, 1, 2.0);
    m3.setElement(0, 2, 3.0);
    m3.setElement(0, 3, 4.0);
    m3.setElement(1, 0, 5.0);
    m3.setElement(1, 1, 6.0);
    m3.setElement(1, 2, 7.0);
    m3.setElement(1, 3, 8.0);
    cout << "Matricea m3:" << endl;
    m3.print();

    // testarea constructorului de copiere
    cout << "\n=== Constructor de copiere ===" << endl;
    Matrix m4(m2);
    cout << "Copia matricei m2:" << endl;
    m4.print();

    // testarea adunarii
    cout << "\n=== Adunarea matricelor m2 + m4 ===" << endl;
    Matrix m5 = m2.add(m4);
    m5.print();

    // testarea scaderii
    cout << "\n=== Scaderea matricelor m2 - m4 ===" << endl;
    Matrix m6 = m2.subtract(m4);
    m6.print();

    // testarea inmultirii cu scalar
    cout << "\n=== Inmultirea matricei m2 cu 2.0 ===" << endl;
    Matrix m7 = m2.multiply(2.0);
    m7.print();

    // testarea erorilor - dimensiuni diferite
    cout << "\n=== Eroare: adunare matrice cu dimensiuni diferite ===" << endl;
    Matrix m8 = m2.add(m3);
    m8.print();

    // testarea erorilor - index invalid
    cout << "\n=== Eroare: acces la element invalid ===" << endl;
    double val = m2.getElement(5, 5);
    cout << "Error code: " << m2.getError() << endl;

    // testarea getElement
    cout << "\n=== Accesarea elementului (1,1) din m2 ===" << endl;
    cout << "m2[1][1] = " << m2.getElement(1, 1) << endl;

    return 0;
}
