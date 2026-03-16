#include <iostream>
#include <cmath>
using namespace std;

class Set {
    int* data;
    int size;
    int capacity;

public:
    // constructori
    Set();
    Set(int cap);
    Set(const Set& other);
    // destructor
    ~Set();

    // operatori ca metode ale clasei
    Set operator+(const Set& other);   // uniunea
    Set operator*(const Set& other);   // intersectia
    Set operator-(const Set& other);   // scaderea

    // operatori ca functii prietene
    friend Set& operator+=(Set& s, int elem);     // inserarea unui element
    friend bool operator==(const Set& a, const Set& b); // comparare la egalitate
    friend bool operator!=(const Set& a, const Set& b);

    // operatori de intrare/iesire
    friend ostream& operator<<(ostream& out, const Set& s);
    friend istream& operator>>(istream& in, Set& s);

    // functie de verificare a apartenentei
    bool contains(int elem) const;

    // getteri
    int getSize() const { return size; }
};

// constructor implicit
Set::Set() {
    capacity = 10;
    size = 0;
    data = new int[capacity];
}

// constructor cu parametru
Set::Set(int cap) {
    capacity = cap;
    size = 0;
    data = new int[capacity];
}

// constructor de copiere
Set::Set(const Set& other) {
    capacity = other.capacity;
    size = other.size;
    data = new int[capacity];
    for (int i = 0; i < size; i++)
        data[i] = other.data[i];
}

// destructor
Set::~Set() {
    delete[] data;
}

// verificarea apartenentei
bool Set::contains(int elem) const {
    for (int i = 0; i < size; i++)
        if (data[i] == elem)
            return true;
    return false;
}

// operator += (functie prietena) - inserarea unui element
Set& operator+=(Set& s, int elem) {
    if (s.contains(elem))
        return s;  // elementul deja exista
    if (s.size >= s.capacity) {
        // marim capacitatea
        s.capacity *= 2;
        int* newData = new int[s.capacity];
        for (int i = 0; i < s.size; i++)
            newData[i] = s.data[i];
        delete[] s.data;
        s.data = newData;
    }
    s.data[s.size] = elem;
    s.size++;
    return s;
}

// operator + (metoda clasei) - uniunea
Set Set::operator+(const Set& other) {
    Set result(*this);  // copiem multimea curenta
    for (int i = 0; i < other.size; i++) {
        if (!result.contains(other.data[i])) {
            result += other.data[i];
        }
    }
    return result;
}

// operator * (metoda clasei) - intersectia
Set Set::operator*(const Set& other) {
    Set result;
    for (int i = 0; i < size; i++) {
        if (other.contains(data[i])) {
            result += data[i];
        }
    }
    return result;
}

// operator - (metoda clasei) - scaderea
Set Set::operator-(const Set& other) {
    Set result;
    for (int i = 0; i < size; i++) {
        if (!other.contains(data[i])) {
            result += data[i];
        }
    }
    return result;
}

// operator == (functie prietena)
bool operator==(const Set& a, const Set& b) {
    if (a.size != b.size)
        return false;
    for (int i = 0; i < a.size; i++) {
        if (!b.contains(a.data[i]))
            return false;
    }
    return true;
}

// operator != (functie prietena)
bool operator!=(const Set& a, const Set& b) {
    return !(a == b);
}

// operator << (functie prietena)
ostream& operator<<(ostream& out, const Set& s) {
    out << "{ ";
    for (int i = 0; i < s.size; i++) {
        out << s.data[i];
        if (i < s.size - 1)
            out << ", ";
    }
    out << " }";
    return out;
}

// operator >> (functie prietena)
istream& operator>>(istream& in, Set& s) {
    int n;
    cout << "Introduceti numarul de elemente: ";
    in >> n;
    cout << "Introduceti elementele: ";
    for (int i = 0; i < n; i++) {
        int elem;
        in >> elem;
        s += elem;
    }
    return in;
}

int main() {
    // === Testul 1: Crearea si afisarea multimilor ===
    cout << "=== Testul 1: Crearea multimilor ===" << endl;
    Set A;
    A += 1; A += 3; A += 5; A += 7; A += 9;
    cout << "A = " << A << endl;

    Set B;
    B += 2; B += 3; B += 5; B += 8; B += 9;
    cout << "B = " << B << endl;

    // === Testul 2: Uniunea ===
    cout << "\n=== Testul 2: Uniunea (A + B) ===" << endl;
    Set C = A + B;
    cout << "A + B = " << C << endl;

    // === Testul 3: Intersectia ===
    cout << "\n=== Testul 3: Intersectia (A * B) ===" << endl;
    Set D = A * B;
    cout << "A * B = " << D << endl;

    // === Testul 4: Scaderea ===
    cout << "\n=== Testul 4: Scaderea (A - B) ===" << endl;
    Set E = A - B;
    cout << "A - B = " << E << endl;

    cout << "\n=== Testul 5: Scaderea (B - A) ===" << endl;
    Set F = B - A;
    cout << "B - A = " << F << endl;

    // === Testul 6: Compararea ===
    cout << "\n=== Testul 6: Compararea ===" << endl;
    Set G;
    G += 1; G += 3; G += 5; G += 7; G += 9;
    cout << "G = " << G << endl;
    cout << "A == G ? " << (A == G ? "Da" : "Nu") << endl;
    cout << "A == B ? " << (A == B ? "Da" : "Nu") << endl;
    cout << "A != B ? " << (A != B ? "Da" : "Nu") << endl;

    // === Testul 7: Verificarea apartenentei ===
    cout << "\n=== Testul 7: Apartenenta ===" << endl;
    cout << "A contine 5? " << (A.contains(5) ? "Da" : "Nu") << endl;
    cout << "A contine 4? " << (A.contains(4) ? "Da" : "Nu") << endl;
    cout << "B contine 8? " << (B.contains(8) ? "Da" : "Nu") << endl;

    // === Testul 8: Inserarea elementelor duplicate ===
    cout << "\n=== Testul 8: Inserare duplicat ===" << endl;
    cout << "A inainte: " << A << " (size=" << A.getSize() << ")" << endl;
    A += 5;  // deja exista
    cout << "A dupa += 5: " << A << " (size=" << A.getSize() << ")" << endl;
    A += 10; // element nou
    cout << "A dupa += 10: " << A << " (size=" << A.getSize() << ")" << endl;

    // === Testul 9: Constructor de copiere ===
    cout << "\n=== Testul 9: Constructor de copiere ===" << endl;
    Set H(A);
    cout << "H (copia lui A) = " << H << endl;
    cout << "H == A ? " << (H == A ? "Da" : "Nu") << endl;

    // === Testul 10: Citirea de la tastatura ===
    cout << "\n=== Testul 10: Citirea de la tastatura ===" << endl;
    Set K;
    cin >> K;
    cout << "K = " << K << endl;
    cout << "A + K = " << (A + K) << endl;

    return 0;
}
