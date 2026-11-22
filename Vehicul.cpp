
#include<iostream>
#include<string>
using namespace std;

class ExceptiePersonalizata : public exception {
public:
    ExceptiePersonalizata(const char* mesaj) : exception(mesaj) {}
};

class Vehicul {
protected:
    const int serie;
    string marca;
    float pret;

public:
    static const float PRET_MINIM;

    Vehicul() : serie(0), marca("Dacia"), pret(5000) {}

    Vehicul(int serieV, string marcaV, float pretV)
        : serie(serieV), marca(marcaV), pret(pretV) {
        if (pret < PRET_MINIM) {
            throw ExceptiePersonalizata("Pret prea mic!");
        }
    }

    virtual void afisare() {
        cout << endl << "Serie: " << serie;
        cout << endl << "Marca: " << marca;
        cout << endl << "Pret: " << pret;
    }

    virtual ~Vehicul() {}

    virtual float getProcentUzura() = 0;
};

const float Vehicul::PRET_MINIM = 100;

class VehiculElectric : public Vehicul {
private:
    int autonomie;

public:
    VehiculElectric() : Vehicul() {
        autonomie = 300;
    }

    VehiculElectric(int serieV, string marcaV,
                    float pretV, int autonomieV)
        : Vehicul(serieV, marcaV, pretV) {
        autonomie = autonomieV;
    }

    void afisare() override {
        Vehicul::afisare();
        cout << endl << "Autonomie: " << autonomie << " km";
    }

    float getProcentUzura() override {
        return 10;
    }
};

class Calcul {
public:
    virtual int calculConsum(int distanta, int consum) = 0;
    virtual int calculCost(int cantitate, int pret) = 0;
    virtual ~Calcul() {}
};

class CalculatorTransport : public Calcul {
public:
    CalculatorTransport() {}

    int calculConsum(int distanta, int consum) override {
        return distanta * consum;
    }

    int calculCost(int cantitate, int pret) override {
        return cantitate * pret;
    }
};

int main() {
    try {
        Vehicul* vehicule[3];

        vehicule[0] = new VehiculElectric(1, "Tesla", 30000, 450);
        vehicule[1] = new VehiculElectric(2, "Dacia", 15000, 300);
        vehicule[2] = new VehiculElectric(3, "BMW", 40000, 500);

        for (int i = 0; i < 3; i++) {
            vehicule[i]->afisare();
            delete vehicule[i];
        }

        Vehicul* vehicul = new VehiculElectric();
        vehicul->afisare();
        delete vehicul;

        Calcul* calculator = new CalculatorTransport();

        cout << endl << "Consum: "
             << calculator->calculConsum(100, 15);

        cout << endl << "Cost: "
             << calculator->calculCost(50, 7);

        delete calculator;

        VehiculElectric test(4, "Renault", 50, 250);
    }
    catch (exception& e) {
        cout << endl << "Exceptie: " << e.what();
    }

    return 0;
}
