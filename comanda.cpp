


#define CRT_SECURO_NO_WARNINGS
#include <iostream>
using namespace std;

class Comanda {
private:
	const int idComanda;
	string numeClient = "X";
	int ziComanda = 0;
	int nrProduse = 0;
	float* preturiProduse;

public:

	//constr fara parametrii
	Comanda() :idComanda(idComanda) {

	};

	int getZiComanda() {
		return this->ziComanda;
	}
	
	void setZiComanda(int ziComanda) {
		this->ziComanda = ziComanda;
	}


	//constr cu toti parametrii
	Comanda(const int idComanda, string numeClient, int ziComanda, int nrProduse, float* preturiProdus) :idComanda(idComanda) {
		this->numeClient = numeClient;
		this->ziComanda = ziComanda;
		this->nrProduse = nrProduse;
		this->preturiProduse = new float[this->nrProduse];
		for (int i = 0; i < nrProduse; i++) {
			this->preturiProduse[i] = preturiProdus[i];
		}
	}


	//constr de copiere
	Comanda(const Comanda& c) :idComanda(c.idComanda) {
		this->numeClient = c.numeClient;
		this->ziComanda = c.ziComanda;
		this->nrProduse = c.nrProduse;
		this->preturiProduse = new float[this->nrProduse];
		for (int i = 0; i < nrProduse; i++) {
			this->preturiProduse[i] = c.preturiProduse[i];
		}
	}


	//destructor
	~Comanda() {
		if (this->preturiProduse != NULL) {
			delete[]this->preturiProduse;
		}
	}





};


int main() {

	Comanda c1;
	cout << c1.getZiComanda() << endl;
	c1.setZiComanda(14);
	cout << c1.getZiComanda() << endl;



}


