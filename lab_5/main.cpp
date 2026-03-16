#include <iostream>
using namespace std;

// ==================== Partea A ====================
// Functie generica: cautarea al doilea element minimal

template <typename T>
T secondMin(T* arr, int size) {
    if (size < 2) {
        cout << "Eroare: masivul trebuie sa aiba cel putin 2 elemente!" << endl;
        return arr[0];
    }

    T min1, min2;

    // initializam min1 si min2
    if (arr[0] < arr[1]) {
        min1 = arr[0];
        min2 = arr[1];
    } else {
        min1 = arr[1];
        min2 = arr[0];
    }

    for (int i = 2; i < size; i++) {
        if (arr[i] < min1) {
            min2 = min1;
            min1 = arr[i];
        } else if (arr[i] < min2) {
            min2 = arr[i];
        }
    }

    return min2;
}

// ==================== Partea B ====================
// Clasa generica Matrix

template <typename T>
class Matrix {
    T* data;
    int rows;
    int cols;

public:
    Matrix();
    Matrix(int r, int c);
    Matrix(const Matrix<T>& other);
    ~Matrix();

    int getRows() const { return rows; }
    int getCols() const { return cols; }

    T& operator()(int i, int j);
    T operator()(int i, int j) const;

    Matrix<T>& operator+=(const Matrix<T>& other);
    Matrix<T>& operator-=(const Matrix<T>& other);
    Matrix<T>& operator*=(T scalar);

    template <typename U>
    friend ostream& operator<<(ostream& out, const Matrix<U>& m);

    template <typename U>
    friend istream& operator>>(istream& in, Matrix<U>& m);
};

// constructor implicit
template <typename T>
Matrix<T>::Matrix() {
    rows = 0;
    cols = 0;
    data = NULL;
}

// constructor cu parametri
template <typename T>
Matrix<T>::Matrix(int r, int c) {
    rows = r;
    cols = c;
    data = new T[rows * cols];
    for (int i = 0; i < rows * cols; i++)
        data[i] = T();
}

// constructor de copiere
template <typename T>
Matrix<T>::Matrix(const Matrix<T>& other) {
    rows = other.rows;
    cols = other.cols;
    if (rows * cols > 0) {
        data = new T[rows * cols];
        for (int i = 0; i < rows * cols; i++)
            data[i] = other.data[i];
    } else {
        data = NULL;
    }
}

// destructor
template <typename T>
Matrix<T>::~Matrix() {
    if (data != NULL)
        delete[] data;
}

// operator () pentru acces la element
template <typename T>
T& Matrix<T>::operator()(int i, int j) {
    return data[i * cols + j];
}

template <typename T>
T Matrix<T>::operator()(int i, int j) const {
    return data[i * cols + j];
}

// operator +=
template <typename T>
Matrix<T>& Matrix<T>::operator+=(const Matrix<T>& other) {
    if (rows != other.rows || cols != other.cols) {
        cout << "Eroare: dimensiunile matricelor nu coincid!" << endl;
        return *this;
    }
    for (int i = 0; i < rows * cols; i++)
        data[i] += other.data[i];
    return *this;
}

// operator -=
template <typename T>
Matrix<T>& Matrix<T>::operator-=(const Matrix<T>& other) {
    if (rows != other.rows || cols != other.cols) {
        cout << "Eroare: dimensiunile matricelor nu coincid!" << endl;
        return *this;
    }
    for (int i = 0; i < rows * cols; i++)
        data[i] -= other.data[i];
    return *this;
}

// operator *=  (inmultire cu scalar)
template <typename T>
Matrix<T>& Matrix<T>::operator*=(T scalar) {
    for (int i = 0; i < rows * cols; i++)
        data[i] *= scalar;
    return *this;
}

// operator <<
template <typename T>
ostream& operator<<(ostream& out, const Matrix<T>& m) {
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            out << m.data[i * m.cols + j] << "\t";
        }
        out << endl;
    }
    return out;
}

// operator >>
template <typename T>
istream& operator>>(istream& in, Matrix<T>& m) {
    cout << "Introduceti elementele matricei (" << m.rows << "x" << m.cols << "):" << endl;
    for (int i = 0; i < m.rows; i++)
        for (int j = 0; j < m.cols; j++) {
            cout << "[" << i << "][" << j << "] = ";
            in >> m.data[i * m.cols + j];
        }
    return in;
}

// ==================== MAIN ====================
int main() {
    // === Partea A: Functia generica secondMin ===
    cout << "========== Partea A: Functia generica secondMin ==========" << endl;

    // Test cu int
    cout << "\n--- Test cu int ---" << endl;
    int arrInt[] = {5, 3, 8, 1, 9, 2, 7};
    int sizeInt = 7;
    cout << "Masiv: ";
    for (int i = 0; i < sizeInt; i++) cout << arrInt[i] << " ";
    cout << endl;
    cout << "Al doilea minim: " << secondMin(arrInt, sizeInt) << endl;

    // Test cu double
    cout << "\n--- Test cu double ---" << endl;
    double arrDbl[] = {3.5, 1.2, 4.8, 0.5, 2.1, 6.7};
    int sizeDbl = 6;
    cout << "Masiv: ";
    for (int i = 0; i < sizeDbl; i++) cout << arrDbl[i] << " ";
    cout << endl;
    cout << "Al doilea minim: " << secondMin(arrDbl, sizeDbl) << endl;

    // Test cu float
    cout << "\n--- Test cu float ---" << endl;
    float arrFlt[] = {10.0f, 20.0f, 5.0f, 15.0f, 3.0f};
    int sizeFlt = 5;
    cout << "Masiv: ";
    for (int i = 0; i < sizeFlt; i++) cout << arrFlt[i] << " ";
    cout << endl;
    cout << "Al doilea minim: " << secondMin(arrFlt, sizeFlt) << endl;

    // Test cu char
    cout << "\n--- Test cu char ---" << endl;
    char arrChr[] = {'d', 'a', 'c', 'b', 'e'};
    int sizeChr = 5;
    cout << "Masiv: ";
    for (int i = 0; i < sizeChr; i++) cout << arrChr[i] << " ";
    cout << endl;
    cout << "Al doilea minim: " << secondMin(arrChr, sizeChr) << endl;

    // === Partea B: Clasa generica Matrix ===
    cout << "\n\n========== Partea B: Clasa generica Matrix ==========" << endl;

    // Test cu Matrix<int>
    cout << "\n--- Matrix<int> 3x3 ---" << endl;
    Matrix<int> m1(3, 3);
    m1(0,0) = 1; m1(0,1) = 2; m1(0,2) = 3;
    m1(1,0) = 4; m1(1,1) = 5; m1(1,2) = 6;
    m1(2,0) = 7; m1(2,1) = 8; m1(2,2) = 9;
    cout << "m1:" << endl << m1;

    Matrix<int> m2(3, 3);
    m2(0,0) = 9; m2(0,1) = 8; m2(0,2) = 7;
    m2(1,0) = 6; m2(1,1) = 5; m2(1,2) = 4;
    m2(2,0) = 3; m2(2,1) = 2; m2(2,2) = 1;
    cout << "m2:" << endl << m2;

    // operator +=
    cout << "--- m1 += m2 ---" << endl;
    m1 += m2;
    cout << m1;

    // operator -=
    cout << "--- m1 -= m2 ---" << endl;
    m1 -= m2;
    cout << m1;

    // operator *=
    cout << "--- m1 *= 3 ---" << endl;
    m1 *= 3;
    cout << m1;

    // Test cu Matrix<double>
    cout << "\n--- Matrix<double> 2x2 ---" << endl;
    Matrix<double> m3(2, 2);
    m3(0,0) = 1.5; m3(0,1) = 2.5;
    m3(1,0) = 3.5; m3(1,1) = 4.5;
    cout << "m3:" << endl << m3;

    Matrix<double> m4(m3);  // constructor de copiere
    cout << "m4 (copia lui m3):" << endl << m4;

    m3 += m4;
    cout << "m3 += m4:" << endl << m3;

    m3 *= 0.5;
    cout << "m3 *= 0.5:" << endl << m3;

    // Test cu Matrix<float>
    cout << "\n--- Matrix<float> 2x3 ---" << endl;
    Matrix<float> m5(2, 3);
    m5(0,0) = 1.1f; m5(0,1) = 2.2f; m5(0,2) = 3.3f;
    m5(1,0) = 4.4f; m5(1,1) = 5.5f; m5(1,2) = 6.6f;
    cout << "m5 (" << m5.getRows() << "x" << m5.getCols() << "):" << endl << m5;

    // Test eroare dimensiuni
    cout << "--- Eroare: m1(3x3) += m5(2x3) ---" << endl;
    Matrix<int> m6(2, 3);
    m1 += m6;

    // Test citirea de la tastatura
    cout << "\n--- Citirea de la tastatura (Matrix<int> 2x2) ---" << endl;
    Matrix<int> m7(2, 2);
    cin >> m7;
    cout << "m7:" << endl << m7;
    m7 *= 2;
    cout << "m7 *= 2:" << endl << m7;

    return 0;
}
