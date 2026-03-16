#include <iostream>
#include <cstring>
using namespace std;

// ==================== Partea A ====================
// Ierarhia: Joc -> JocSportiv -> Volei

class Joc {
    char* denumire;
    int nrJucatori;

public:
    Joc();
    Joc(const char* den, int nj);
    Joc(const Joc& other);
    ~Joc();

    Joc& operator=(const Joc& other);
    friend ostream& operator<<(ostream& out, const Joc& j);

    const char* getDenumire() const { return denumire; }
    int getNrJucatori() const { return nrJucatori; }
    void setDenumire(const char* den);
    void setNrJucatori(int nj) { nrJucatori = nj; }
};

Joc::Joc() {
    denumire = new char[1];
    denumire[0] = '\0';
    nrJucatori = 0;
}

Joc::Joc(const char* den, int nj) {
    denumire = new char[strlen(den) + 1];
    strcpy(denumire, den);
    nrJucatori = nj;
}

Joc::Joc(const Joc& other) {
    denumire = new char[strlen(other.denumire) + 1];
    strcpy(denumire, other.denumire);
    nrJucatori = other.nrJucatori;
}

Joc::~Joc() {
    delete[] denumire;
}

Joc& Joc::operator=(const Joc& other) {
    if (this != &other) {
        delete[] denumire;
        denumire = new char[strlen(other.denumire) + 1];
        strcpy(denumire, other.denumire);
        nrJucatori = other.nrJucatori;
    }
    return *this;
}

void Joc::setDenumire(const char* den) {
    delete[] denumire;
    denumire = new char[strlen(den) + 1];
    strcpy(denumire, den);
}

ostream& operator<<(ostream& out, const Joc& j) {
    out << "Joc: " << j.denumire << ", Jucatori: " << j.nrJucatori;
    return out;
}

// Clasa derivata JocSportiv
class JocSportiv : public Joc {
    char* tipSport;  // interior, exterior, etc.
    int durata;      // durata in minute

public:
    JocSportiv();
    JocSportiv(const char* den, int nj, const char* tip, int dur);
    JocSportiv(const JocSportiv& other);
    ~JocSportiv();

    JocSportiv& operator=(const JocSportiv& other);
    friend ostream& operator<<(ostream& out, const JocSportiv& js);

    const char* getTipSport() const { return tipSport; }
    int getDurata() const { return durata; }
    void setTipSport(const char* tip);
    void setDurata(int dur) { durata = dur; }
};

JocSportiv::JocSportiv() : Joc() {
    tipSport = new char[1];
    tipSport[0] = '\0';
    durata = 0;
}

JocSportiv::JocSportiv(const char* den, int nj, const char* tip, int dur)
    : Joc(den, nj) {
    tipSport = new char[strlen(tip) + 1];
    strcpy(tipSport, tip);
    durata = dur;
}

JocSportiv::JocSportiv(const JocSportiv& other) : Joc(other) {
    tipSport = new char[strlen(other.tipSport) + 1];
    strcpy(tipSport, other.tipSport);
    durata = other.durata;
}

JocSportiv::~JocSportiv() {
    delete[] tipSport;
}

JocSportiv& JocSportiv::operator=(const JocSportiv& other) {
    if (this != &other) {
        Joc::operator=(other);
        delete[] tipSport;
        tipSport = new char[strlen(other.tipSport) + 1];
        strcpy(tipSport, other.tipSport);
        durata = other.durata;
    }
    return *this;
}

void JocSportiv::setTipSport(const char* tip) {
    delete[] tipSport;
    tipSport = new char[strlen(tip) + 1];
    strcpy(tipSport, tip);
}

ostream& operator<<(ostream& out, const JocSportiv& js) {
    out << (const Joc&)js << ", Tip sport: " << js.tipSport
        << ", Durata: " << js.durata << " min";
    return out;
}

// Clasa derivata Volei
class Volei : public JocSportiv {
    int nrSeturi;
    int punctePerSet;

public:
    Volei();
    Volei(const char* den, int nj, const char* tip, int dur, int seturi, int puncte);
    Volei(const Volei& other);
    ~Volei();

    Volei& operator=(const Volei& other);
    friend ostream& operator<<(ostream& out, const Volei& v);

    int getNrSeturi() const { return nrSeturi; }
    int getPunctePerSet() const { return punctePerSet; }
    void setNrSeturi(int s) { nrSeturi = s; }
    void setPunctePerSet(int p) { punctePerSet = p; }
};

Volei::Volei() : JocSportiv() {
    nrSeturi = 0;
    punctePerSet = 0;
}

Volei::Volei(const char* den, int nj, const char* tip, int dur, int seturi, int puncte)
    : JocSportiv(den, nj, tip, dur) {
    nrSeturi = seturi;
    punctePerSet = puncte;
}

Volei::Volei(const Volei& other) : JocSportiv(other) {
    nrSeturi = other.nrSeturi;
    punctePerSet = other.punctePerSet;
}

Volei::~Volei() {
    // nrSeturi si punctePerSet nu necesita eliberare
}

Volei& Volei::operator=(const Volei& other) {
    if (this != &other) {
        JocSportiv::operator=(other);
        nrSeturi = other.nrSeturi;
        punctePerSet = other.punctePerSet;
    }
    return *this;
}

ostream& operator<<(ostream& out, const Volei& v) {
    out << (const JocSportiv&)v << ", Seturi: " << v.nrSeturi
        << ", Puncte/set: " << v.punctePerSet;
    return out;
}

// ==================== Partea B ====================
// Compozitie: Roata, Automobil, Autocamion (derivat din Automobil)

class Roata {
    double raza;

public:
    Roata();
    Roata(double r);
    Roata(const Roata& other);
    ~Roata();

    double getRaza() const { return raza; }
    void setRaza(double r) { raza = r; }

    friend ostream& operator<<(ostream& out, const Roata& r);
};

Roata::Roata() : raza(0) {}
Roata::Roata(double r) : raza(r) {}
Roata::Roata(const Roata& other) : raza(other.raza) {}
Roata::~Roata() {}

ostream& operator<<(ostream& out, const Roata& r) {
    out << "Roata(raza=" << r.raza << ")";
    return out;
}

// Clasa Automobil (contine roti - compozitie)
class Automobil {
    char* firma;
    Roata roti[4];  // 4 roti - compozitie

public:
    Automobil();
    Automobil(const char* f, double razaRoti);
    Automobil(const Automobil& other);
    ~Automobil();

    Automobil& operator=(const Automobil& other);
    friend ostream& operator<<(ostream& out, const Automobil& a);

    const char* getFirma() const { return firma; }
    void setFirma(const char* f);
    Roata getRotie(int i) const;
};

Automobil::Automobil() {
    firma = new char[1];
    firma[0] = '\0';
}

Automobil::Automobil(const char* f, double razaRoti) {
    firma = new char[strlen(f) + 1];
    strcpy(firma, f);
    for (int i = 0; i < 4; i++)
        roti[i] = Roata(razaRoti);
}

Automobil::Automobil(const Automobil& other) {
    firma = new char[strlen(other.firma) + 1];
    strcpy(firma, other.firma);
    for (int i = 0; i < 4; i++)
        roti[i] = other.roti[i];
}

Automobil::~Automobil() {
    delete[] firma;
}

Automobil& Automobil::operator=(const Automobil& other) {
    if (this != &other) {
        delete[] firma;
        firma = new char[strlen(other.firma) + 1];
        strcpy(firma, other.firma);
        for (int i = 0; i < 4; i++)
            roti[i] = other.roti[i];
    }
    return *this;
}

void Automobil::setFirma(const char* f) {
    delete[] firma;
    firma = new char[strlen(f) + 1];
    strcpy(firma, f);
}

Roata Automobil::getRotie(int i) const {
    if (i >= 0 && i < 4)
        return roti[i];
    return Roata();
}

ostream& operator<<(ostream& out, const Automobil& a) {
    out << "Automobil: " << a.firma << endl;
    for (int i = 0; i < 4; i++)
        out << "  " << a.roti[i] << endl;
    return out;
}

// Clasa derivata Autocamion
class Autocamion : public Automobil {
    double tonaj;

public:
    Autocamion();
    Autocamion(const char* f, double razaRoti, double t);
    Autocamion(const Autocamion& other);
    ~Autocamion();

    Autocamion& operator=(const Autocamion& other);
    friend ostream& operator<<(ostream& out, const Autocamion& ac);

    double getTonaj() const { return tonaj; }
    void setTonaj(double t) { tonaj = t; }
};

Autocamion::Autocamion() : Automobil(), tonaj(0) {}

Autocamion::Autocamion(const char* f, double razaRoti, double t)
    : Automobil(f, razaRoti), tonaj(t) {}

Autocamion::Autocamion(const Autocamion& other)
    : Automobil(other), tonaj(other.tonaj) {}

Autocamion::~Autocamion() {}

Autocamion& Autocamion::operator=(const Autocamion& other) {
    if (this != &other) {
        Automobil::operator=(other);
        tonaj = other.tonaj;
    }
    return *this;
}

ostream& operator<<(ostream& out, const Autocamion& ac) {
    out << (const Automobil&)ac;
    out << "  Tonaj: " << ac.tonaj << " tone" << endl;
    return out;
}

// ==================== MAIN ====================
int main() {
    cout << "========== PARTEA A: Mostenire ==========" << endl;

    // Testarea clasei Joc
    cout << "\n--- Clasa Joc ---" << endl;
    Joc j1("Sah", 2);
    cout << j1 << endl;

    Joc j2;
    j2 = j1;  // operator de atribuire
    cout << "Copie j2: " << j2 << endl;

    // Testarea clasei JocSportiv
    cout << "\n--- Clasa JocSportiv ---" << endl;
    JocSportiv js1("Fotbal", 22, "exterior", 90);
    cout << js1 << endl;

    JocSportiv js2(js1);  // constructor de copiere
    js2.setDenumire("Handbal");
    js2.setNrJucatori(14);
    js2.setDurata(60);
    cout << "js2: " << js2 << endl;

    // Testarea clasei Volei
    cout << "\n--- Clasa Volei ---" << endl;
    Volei v1("Volei", 12, "interior", 60, 5, 25);
    cout << v1 << endl;

    Volei v2;
    v2 = v1;  // operator de atribuire
    v2.setNrSeturi(3);
    v2.setPunctePerSet(21);
    cout << "v2 (modificat): " << v2 << endl;

    // Constructor de copiere Volei
    Volei v3(v1);
    cout << "v3 (copia lui v1): " << v3 << endl;

    // Principiul de substitutie
    cout << "\n--- Principiul de substitutie ---" << endl;
    Joc* ptr = &v1;
    cout << "Prin pointer Joc*: " << *ptr << endl;

    cout << "\n\n========== PARTEA B: Compozitie ==========" << endl;

    // Testarea clasei Roata
    cout << "\n--- Clasa Roata ---" << endl;
    Roata r1(30.5);
    cout << r1 << endl;

    Roata r2(r1);
    r2.setRaza(35.0);
    cout << "r2: " << r2 << endl;

    // Testarea clasei Automobil
    cout << "\n--- Clasa Automobil ---" << endl;
    Automobil a1("Toyota", 32.0);
    cout << a1;

    Automobil a2("BMW", 35.5);
    cout << a2;

    // Operator de atribuire
    Automobil a3;
    a3 = a1;
    a3.setFirma("Honda");
    cout << "a3 (atribuit de la a1, redenumit): " << endl << a3;

    // Testarea clasei Autocamion
    cout << "\n--- Clasa Autocamion ---" << endl;
    Autocamion ac1("MAN", 55.0, 18.5);
    cout << ac1;

    Autocamion ac2("Volvo", 50.0, 25.0);
    cout << ac2;

    // Constructor de copiere
    Autocamion ac3(ac1);
    ac3.setFirma("DAF");
    ac3.setTonaj(20.0);
    cout << "ac3 (copie modificata): " << endl << ac3;

    // Operator de atribuire
    Autocamion ac4;
    ac4 = ac2;
    cout << "ac4 (atribuit de la ac2): " << endl << ac4;

    return 0;
}
