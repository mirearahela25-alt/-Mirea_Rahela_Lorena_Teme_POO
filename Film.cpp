#include<iostream>
using namespace std;
#pragma warning (disable:4996)



class Film
{
private:

	char* nume;
	unsigned int nr_cinematografe;
	float* incasari;
	const int id;



public:
	static int nr_filme;

	~Film()
	{
		delete[] this->nume;
		delete[] this->incasari;
		Film::nr_filme--;
	}



	// nu implementam cosnt fara param.

	Film(int idDat) :id(idDat)
	{
		this->nume = new char[strlen("Necunoscut") + 1];
		strcpy(this->nume, "Necunoscut");
		this->incasari = NULL;
		this->nr_cinematografe = 0;
		Film::nr_filme++;
	}

	Film(int idDat, const char* numeDat, float* incasariDate, int nrDate) :id(idDat)
	{
		this->nume = new char[strlen(numeDat) + 1];
		strcpy(this->nume, numeDat);
		this->incasari = new float[nrDate];
		for (int i = 0; i < nrDate; i++) {
			this->incasari[i] = incasariDate[i];
		}
		this->nr_cinematografe = nrDate;
		Film::nr_filme++;
	}


	Film(const Film& sursa) :id(sursa.id)
	{
		this->nume = new char[strlen(sursa.nume) + 1];
		strcpy(this->nume, sursa.nume);
		this->incasari = new float[sursa.nr_cinematografe];
		for (int i = 0; i < sursa.nr_cinematografe; i++) {
			this->incasari[i] = sursa.incasari[i];
		}
		this->nr_cinematografe = sursa.nr_cinematografe;
		Film::nr_filme++;
	}



	Film& operator= (const Film& sursa)
	{
		if (this != &sursa) {
			delete[] this->incasari;
			delete[] this->nume;
			this->nume = new char[strlen(sursa.nume) + 1];
			strcpy(this->nume, sursa.nume);
			this->incasari = new float[sursa.nr_cinematografe];
			for (int i = 0; i < sursa.nr_cinematografe; i++) {
				this->incasari[i] = sursa.incasari[i];
			}
			this->nr_cinematografe = sursa.nr_cinematografe;
		}

		return *this;
	}


	char* getNume()
	{
		return this->nume;
	}



	int getNrCinematografe()
	{
		return this->nr_cinematografe;
	}


	float incasareMinima()
	{
		float min = 0;
		if (this->nr_cinematografe > 0) {
			min = this->incasari[0];
			for (int i = 0; i < this->nr_cinematografe; i++)
			{
				if (min > this->incasari[i])
				{
					min = this->incasari[i];
				}
			}



		}



		return min;
	}


	void setIncasari(float* incasariDate, int nrDate)
	{
		if (nrDate > 0 && incasariDate != NULL) {
			delete[] this->incasari;
			this->incasari = new float[nrDate];
			for (int i = 0; i < nrDate; i++) {
				this->incasari[i] = incasariDate[i];
			}
			this->nr_cinematografe = nrDate;

		}


	}


	void adauga(float valNoua)
	{
		float* vn = new float[this->nr_cinematografe + 1];
		for (int i = 0; i < this->nr_cinematografe; i++)
		{
			vn[i] = this->incasari[i];
		}
		vn[this->nr_cinematografe] = valNoua;
		delete[] this->incasari;
		this->incasari = vn;
		this->nr_cinematografe++;
	}


	Film operator+ (float valNoua)
	{
		Film copie(*this);

		// alg.
		copie.adauga(valNoua);


		return copie;

	}


	float operator()()
	{
		float s = 0;
		for (int i = 0; i < this->nr_cinematografe; i++)
		{
			s += this->incasari[i];
		}

		return s;

	}


	friend ostream& operator<< (ostream& out, Film sursa);



	float& operator[](int index)
	{
		if (index >= 0 && index < this->nr_cinematografe)
		{
			return this->incasari[index];
		}
		else {
			throw new exception();
		}
	}



	bool operator== (Film sursa)
	{
		if (strcmpi(this->nume, sursa.nume) == 0)
		{
			return true;
		}
		else {
			return false;
		}


	}




};
int Film::nr_filme = 0;



ostream& operator<< (ostream& out, Film sursa)
{
	out << sursa.nume << ", cu id " << sursa.id << ", a fost difuzat in " << sursa.nr_cinematografe << " cinematografe, inregistrand veniturile: ";
	for (int i = 0; i < sursa.nr_cinematografe; i++)
	{
		out << sursa.incasari[i] << " ";
	}
	out << endl;



	return out;
}



int main()
{

	Film f2(100);
	cout << f2.getNume() << endl;
	cout << f2.getNrCinematografe() << endl;

	float incasari[2]{ 10.6,5.2 };
	Film f3(101, "Stapanul inelelor:Intoarcerea regelui", incasari, 2);
	Film f4 = f3;
	cout << f4.incasareMinima() << endl;
	cout << f4;
	float incasari2[3]{ 11.6,7.8,20.6 };
	f3.setIncasari(incasari2, 3);
	cout << f3.incasareMinima() << endl;
	f2 = f4 = f3;
	cout << f4.incasareMinima() << endl;
	cout << f2.incasareMinima() << endl;


	Film* pf5 = new Film(102, "Harry poter si camera scretelor", incasari, 2);

	Film f6 = (*pf5) + 2.8;
	cout << pf5->getNrCinematografe() << endl;
	cout << f6.getNrCinematografe() << endl;
	cout << f6.incasareMinima() << endl;

	delete pf5;//decalzaocare spatiu ocupat de pf5 

	cout << "In aplicatie sunt in total " << Film::nr_filme << endl;

	cout << "Incasarile totale sunt: " << f2() << endl;
	f2[0] = 1.3;
	cout << f2[0] << endl;

	if (f2 == f3)
	{
		cout << "este acealsi nume " << endl;
	}
	else {
		cout << "au nume diferite" << endl;
	}


	return 0;
}
