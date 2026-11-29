#include <iostream>
#include <string>

using namespace std;

class Prajitura {
private:
    float pret = 0;

public:
    Prajitura() {}

    Prajitura(float pret) {
        this->pret = pret;
    }

    float getPret() {
        return this->pret;
    }
};

class Cofetarie {
private:
    Prajitura* prajituri;
    int nrPrajituri;
    string denumire;

public:
    Cofetarie(int nrP, string den, float* preturi) {
        this->nrPrajituri = nrP;
        this->denumire = den;
        this->prajituri = new Prajitura[nrP];

        for (int i = 0; i < nrP; i++) {
            this->prajituri[i] = Prajitura(preturi[i]);
        }
    }

    Prajitura& operator[](int index) {
        if (index >= 0 && index < this->nrPrajituri) {
            return this->prajituri[index];
        }
        else {
            throw "Index-ul este in afara intervalului!";
        }
    }

    string getDenumire() {
        return this->denumire;
    }

    Cofetarie(const Cofetarie& c) {
        this->nrPrajituri = c.nrPrajituri;
        this->denumire = c.denumire;

        if (c.prajituri != nullptr) {
            this->prajituri = new Prajitura[c.nrPrajituri];

            for (int i = 0; i < c.nrPrajituri; i++) {
                this->prajituri[i] = c.prajituri[i];
            }
        }
        else {
            this->prajituri = nullptr;
        }
    }

    ~Cofetarie() {
        if (this->prajituri != nullptr) {
            delete[] this->prajituri;
        }
    }
};

int main() {
    float* preturi = new float[2] {15, 25};

    Cofetarie c1(2, "Delice", preturi);

    cout << endl << "Pretul primei prajituri din cofetaria "
        << c1.getDenumire() << " este de "
        << c1[0].getPret() << " lei.";

    delete[] preturi;

    Cofetarie c2 = c1;

    cout << endl << "Pretul celei de-a doua prajituri din cofetaria "
        << c2.getDenumire() << " este de "
        << c2[1].getPret() << " lei.";

    return 0;
}
