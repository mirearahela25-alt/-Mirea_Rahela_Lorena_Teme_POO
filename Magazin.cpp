#include<iostream>
using namespace std;
#pragma warning ( disable:4996) // ca sa nu va mai dea eroare la strcpy 


class Magazin
{
private:


	 
	char* nume;
	bool stare;
	int nrVenituri;
	float* venituri;
	double cheltuieli;
	const int anInfiintare=2004;

	
	static int anCurent;
	
  const int id;
	static int contor;



	
public:


	void afisareNume()
	{
		cout << "Numele este: " << this->nume << endl;
	}


	void afisare ()
	{
		cout << "Numele este: " << this->nume << endl;
		cout << "An infiintare  : " << this->anInfiintare << endl;
		cout << "chel   : " << this->cheltuieli << endl;
		 
	}


	Magazin() :id(Magazin::contor++)
	{
		this->cheltuieli = 0;
		this->stare = false;
		this->nume = new char[strlen("na") + 1];
		strcpy(this->nume, "na");
		this->nrVenituri = 0;
		this->venituri = NULL;
	}




	Magazin(const char* numeDat, int anInfiintareDat,bool stareData, double chelDat, int nrVenituriDate, float* venituriDate):anInfiintare(anInfiintareDat) , id(Magazin::contor++)
	{
		 
		if (chelDat >= 0) {
			this->cheltuieli = chelDat;
		}
		else {
			this->cheltuieli = 0;
		}

		this->stare = stareData;


		if (strlen(numeDat) > 2) {
			this->nume = new char[strlen(numeDat) + 1];
			strcpy(this->nume, numeDat);
		}
		else {
			this->nume = new char[strlen("na") + 1];
			strcpy(this->nume, "na");
		}


		if (nrVenituriDate > 0 && venituriDate != NULL) {
			this->nrVenituri = nrVenituriDate;
			this->venituri = new float[nrVenituriDate];
			for (int i = 0; i < nrVenituriDate; i++)
			{
				if (venituriDate[i] >= 0) {
					this->venituri[i] = venituriDate[i];
				}
				else {
					this->venituri[i] = 0;
				}

			}
		}
		else {
			this->nrVenituri = 0;
			this->venituri = NULL;
		}



	}



	Magazin(const char* numeDat, double chelDat):id(Magazin::contor++)
	{
		this->stare = false;

		if (strlen(numeDat) > 2) {
			this->nume = new char[strlen(numeDat) + 1];
			strcpy(this->nume, numeDat);
		}
		else {
			this->nume = new char[strlen("na") + 1];
			strcpy(this->nume, "na");
		}
		if (chelDat >= 0) {
			this->cheltuieli = chelDat;
		}
		else {
			this->cheltuieli = 0;
		}

		this->nrVenituri = 0;
		this->venituri = NULL;

	}

	~Magazin()
	{
		 Magazin::contor--;
		delete[] this->nume;
		delete[] this->venituri;
	}

	Magazin(const Magazin& sursa):anInfiintare( sursa.anInfiintare),id(Magazin::contor++)
	{
		this->stare = sursa.stare;
		this->nume = new char[strlen(sursa.nume) + 1];
		strcpy(this->nume, sursa.nume);
		this->cheltuieli = sursa.cheltuieli;
		this->nrVenituri = sursa.nrVenituri;
		this->venituri = new float[sursa.nrVenituri];
		for (int i = 0; i < sursa.nrVenituri; i++)
		{
			this->venituri[i] = sursa.venituri[i];
		}
	}

	Magazin& operator=   (const Magazin& sursa)
	{

		if (this != &sursa) {
			delete[] this->nume;
			delete[] this->venituri;
			this->stare = sursa.stare;
			this->nume = new char[strlen(sursa.nume) + 1];
			strcpy(this->nume, sursa.nume);
			this->cheltuieli = sursa.cheltuieli;
			this->nrVenituri = sursa.nrVenituri;
			this->venituri = new float[sursa.nrVenituri];
			for (int i = 0; i < sursa.nrVenituri; i++)
			{
				this->venituri[i] = sursa.venituri[i];
			}
		}



		return *this;
	}
	

	
	float getCheltuieli() {
		return this->cheltuieli;
	}

	bool getStare() {
		return this->stare;
	}

	char* getNume()
	{
		char* copie_nume; 
		copie_nume = new char[strlen(this->nume) + 1];
		strcpy(copie_nume, this->nume);
		return copie_nume;
	}


	char* getNumeEasy() {
		return this->nume;
	}

	int getAnInfiintare()
	{
		return this->anInfiintare;
	}


	static int getAnCurent() {
		return Magazin::anCurent;
	}

	
	void setNume(const char* numeNou)
	{
		if (strlen(numeNou) > 2)
		{
			delete[] this->nume;
			this->nume = new char[strlen(numeNou) + 1];
			strcpy(this->nume, numeNou);
		}

	}

 
	void setVenituri(int nrVenituriDate, float* venituriDate)
	{
		if (nrVenituriDate > 0 && venituriDate != NULL) {
			delete[]this->venituri;
			this->nrVenituri = nrVenituriDate;
			this->venituri = new float[nrVenituriDate];
			for (int i = 0; i < nrVenituriDate; i++)
			{
				if (venituriDate[i] >= 0) {
					this->venituri[i] = venituriDate[i];
				}
				else {
					this->venituri[i] = 0;
				}

			}
		}
	}






	void setCheltuieli(double chelNoi)
	{
		if (chelNoi >= 0) {
			this->cheltuieli = chelNoi;
		}
	}

	void setStare(bool s) {
		this->stare = s; 
	}

	static void setAnCurent(int anNou)
	{
		if (anNou >= 2000) {
			Magazin::anCurent = anNou;
		}
	}

 

	friend ostream& operator<< (ostream& out, Magazin sursa);
	  friend istream& operator>> (istream& in, Magazin& sursa);




	  void maresteCheltuieli(float val)
	  {
		  this->cheltuieli += val;
	  }


	
	Magazin& operator+= (float val) {
		  this->cheltuieli += val;
		  return *this;
	}

	
	Magazin operator+(float val) {
		Magazin copie(*this); //copia obiectului
		copie.cheltuieli += val;
	}




	bool operator>= (float val)
	{
		if (this->cheltuieli >= val) {
			return true;
		}
		else {
			return false;
		}
	}




	Magazin& operator++() { 
		this->cheltuieli += 100;
		return *this;
    }

	Magazin operator++(int) {   
		Magazin copie(*this);
		this->cheltuieli += 100;
		return copie;
	}




	float operator[] (int index) {
		if (index >= 0 && this->nrVenituri) {
			return this->venituri[index];
		}
		else {
			throw new exception();
		}
	}



	void operator()(float val) {
		this->cheltuieli += val;
	}



	explicit operator float(){
		return this->cheltuieli;
	}






	bool operator! () {
		return !this->stare;
	}



	void operator~ () {
		if (this->stare == 1) {
			this->stare = false;
		}
		else {
			this->stare = true;
		}
	}



};


int Magazin::anCurent = 2025;
int Magazin::contor = 0;




ostream& operator<< ( ostream & out , Magazin sursa) 
{

	out << "Nume : " << sursa.nume << endl;
	out << "id : " << sursa.id << endl;
	out << "an : " << sursa.anInfiintare << endl;
	out << "stare : " << sursa.stare << endl;
	out << "chel : " << sursa.cheltuieli << endl;
	out << "nr veni : " << sursa.nrVenituri << endl;
	out << "veniturile: " ;
	for (int i = 0; i < sursa.nrVenituri; i++) {
		out << sursa.venituri[i] << " ";
	}
	out << endl << endl;
 
	return out; 
}

istream& operator>> (istream& in, Magazin& sursa) 
{


	cout << "Das numele: ";
	char buffer[200];
	in >> buffer; 
	sursa.setNume(buffer);


	cout << "Da starea: ";
	in >> sursa.stare;


	cout << "Da chel: ";
	float chel;
	in >> chel;
	sursa.setCheltuieli(chel);

	int nr;
	float aux[200];
	cout << "Da nr de venituri: ";
	in >> nr;
	for (int i = 0; i < nr; i++) {
		cout << "Da venitul pt incasarea " << i + 1 << ": ";
		in >> aux[i];
	}
	sursa.setVenituri(nr, aux);



	return in;
}


int main()
{

	int x; 
	x = 6;

	Magazin y;

	float  venituri_db[3] = { 100,500,300 };

	Magazin z;



	y.afisareNume();

	z.afisareNume();




	Magazin z2("La 2 pasi",2005, true, 400.0, 3, venituri_db);

	Magazin z3("Mega",2008, false, 500.0, 3, venituri_db);


	float sumaZ2_Z3 = z2.getCheltuieli() + z3.getCheltuieli();


	Magazin* pm;
	pm = new Magazin();
	pm->afisareNume();
	delete pm;
	pm = NULL;
	


	z.afisareNume();
	z3.afisareNume();
	z2.afisareNume();
	y.afisareNume();

	Magazin z4(z2);


	z = z2;


	
	float totalCheluieli_Z4_z3;
	totalCheluieli_Z4_z3 = z3.getCheltuieli() + z4.getCheltuieli();

	z3.setNume("SRL MEHA IMAGE");


	char* numeZ3 = z3.getNume();
	 
	cout <<  numeZ3 << endl;

	delete[] numeZ3;
 
	 
	cout << z3.getNumeEasy() << endl;


	z3.setNume("SRL MEGA");


	cout << Magazin::getAnCurent() << endl;
	Magazin::setAnCurent(2026);

	cout << endl;
	cout << z3<<z<<z2;




	cin >> z3;
	cout << z3;


	cout << z2;
	z2.maresteCheltuieli(200);
	
	z2 += 200;  

	z2 = z2 + 200.0; 

	z2++;


	float yz = (float)z2;



	return 0;
}







