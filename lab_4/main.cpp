#include <iostream>
#include <cmath>
using namespace std;

// Clasa abstracta de baza
class Number {
public:
    virtual double media() const = 0;  // functie pur virtuala
    virtual void print() const = 0;
    virtual const char* getType() const = 0;
    virtual ~Number() {}
};

// Clasa derivata Complex
class Complex : public Number {
    double re, im;

public:
    Complex() : re(0), im(0) {}
    Complex(double r, double i) : re(r), im(i) {}
    Complex(const Complex& other) : re(other.re), im(other.im) {}
    ~Complex() {}

    // media = media aritmetica a partii reale si imaginare
    double media() const {
        return (re + im) / 2.0;
    }

    void print() const {
        cout << re;
        if (im >= 0) cout << "+";
        cout << im << "i";
    }

    const char* getType() const { return "Complex"; }

    double getRe() const { return re; }
    double getIm() const { return im; }
    double modul() const { return sqrt(re * re + im * im); }
};

// Clasa derivata Vector (10 elemente)
class Vector : public Number {
    double data[10];

public:
    Vector() {
        for (int i = 0; i < 10; i++)
            data[i] = 0;
    }

    Vector(double arr[], int n) {
        for (int i = 0; i < 10; i++) {
            if (i < n)
                data[i] = arr[i];
            else
                data[i] = 0;
        }
    }

    Vector(const Vector& other) {
        for (int i = 0; i < 10; i++)
            data[i] = other.data[i];
    }

    ~Vector() {}

    // media = media aritmetica a elementelor vectorului
    double media() const {
        double sum = 0;
        for (int i = 0; i < 10; i++)
            sum += data[i];
        return sum / 10.0;
    }

    void print() const {
        cout << "[ ";
        for (int i = 0; i < 10; i++) {
            cout << data[i];
            if (i < 9) cout << ", ";
        }
        cout << " ]";
    }

    const char* getType() const { return "Vector"; }

    double getElement(int i) const {
        if (i >= 0 && i < 10) return data[i];
        return 0;
    }

    void setElement(int i, double val) {
        if (i >= 0 && i < 10) data[i] = val;
    }
};

// Clasa derivata Matrix (2x2)
class Matrix : public Number {
    double data[2][2];

public:
    Matrix() {
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 2; j++)
                data[i][j] = 0;
    }

    Matrix(double a, double b, double c, double d) {
        data[0][0] = a; data[0][1] = b;
        data[1][0] = c; data[1][1] = d;
    }

    Matrix(const Matrix& other) {
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 2; j++)
                data[i][j] = other.data[i][j];
    }

    ~Matrix() {}

    // media = media aritmetica a elementelor matricei
    double media() const {
        double sum = 0;
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 2; j++)
                sum += data[i][j];
        return sum / 4.0;
    }

    void print() const {
        cout << "| " << data[0][0] << "  " << data[0][1] << " |" << endl;
        cout << "| " << data[1][0] << "  " << data[1][1] << " |";
    }

    const char* getType() const { return "Matrix"; }

    double getElement(int i, int j) const {
        if (i >= 0 && i < 2 && j >= 0 && j < 2) return data[i][j];
        return 0;
    }

    void setElement(int i, int j, double val) {
        if (i >= 0 && i < 2 && j >= 0 && j < 2) data[i][j] = val;
    }

    double determinant() const {
        return data[0][0] * data[1][1] - data[0][1] * data[1][0];
    }
};

int main() {
    // Testarea fiecarei clase individual
    cout << "=== Testarea clasei Complex ===" << endl;
    Complex c1(3.0, 4.0);
    cout << "c1 = "; c1.print(); cout << endl;
    cout << "Media: " << c1.media() << endl;
    cout << "Modul: " << c1.modul() << endl;

    Complex c2(7.5, -2.5);
    cout << "c2 = "; c2.print(); cout << endl;
    cout << "Media: " << c2.media() << endl;

    cout << "\n=== Testarea clasei Vector ===" << endl;
    double arr1[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    Vector v1(arr1, 10);
    cout << "v1 = "; v1.print(); cout << endl;
    cout << "Media: " << v1.media() << endl;

    double arr2[] = {2.5, 4.0, 6.5, 8.0, 10.5};
    Vector v2(arr2, 5);
    cout << "v2 = "; v2.print(); cout << endl;
    cout << "Media: " << v2.media() << endl;

    cout << "\n=== Testarea clasei Matrix ===" << endl;
    Matrix m1(1.0, 2.0, 3.0, 4.0);
    cout << "m1:" << endl; m1.print(); cout << endl;
    cout << "Media: " << m1.media() << endl;
    cout << "Determinant: " << m1.determinant() << endl;

    Matrix m2(5.0, 10.0, 15.0, 20.0);
    cout << "m2:" << endl; m2.print(); cout << endl;
    cout << "Media: " << m2.media() << endl;

    // === Polimorfismul: masivul de pointeri la clasa abstracta ===
    cout << "\n=== Polimorfism: masiv de pointeri Number* ===" << endl;

    Number* numbers[5];
    numbers[0] = new Complex(1.0, 5.0);
    numbers[1] = new Complex(3.0, -1.0);
    numbers[2] = new Vector(arr1, 10);
    numbers[3] = new Matrix(2.0, 4.0, 6.0, 8.0);
    numbers[4] = new Matrix(10.0, 20.0, 30.0, 40.0);

    for (int i = 0; i < 5; i++) {
        cout << "\nnumbers[" << i << "] - Tip: " << numbers[i]->getType() << endl;
        cout << "  Valoare: "; numbers[i]->print(); cout << endl;
        cout << "  Media: " << numbers[i]->media() << endl;
    }

    // Eliberarea memoriei
    for (int i = 0; i < 5; i++)
        delete numbers[i];

    // Demonstrarea polimorfismului cu referinta
    cout << "\n=== Polimorfism cu referinta ===" << endl;
    Complex c3(6.0, 8.0);
    Matrix m3(1.0, 1.0, 1.0, 1.0);

    Number& ref1 = c3;
    Number& ref2 = m3;

    cout << "ref1 (Complex): tip=" << ref1.getType() << ", media=" << ref1.media() << endl;
    cout << "ref2 (Matrix): tip=" << ref2.getType() << ", media=" << ref2.media() << endl;

    return 0;
}
