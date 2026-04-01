#include <iostream>
#include <ctime>
#include <fstream>
#include <string>
#include "Gracz.h"
#include "Pole.h"
#include "Czlowiek.h"
#include "AI.h"
#include "Statek.h"
using namespace std;

int main() {

	srand(time(NULL));
	Czlowiek c1;         // obiekt Czlowiek
	char nick[50];       // nick gracza
	AI a1;               // obiekt AI
	Gracz* p1 = &c1;     // p1 - czlowiek
	Gracz* p2 = &a1;     // p2 - AI
	Pole pole1[10][10];  // pole gracza
	Pole pole2[10][10];  // pole AI
	Statek SG1[5];       // statki gracza
	Statek SG2[5];       // statki AI

	ofstream log;                            // plik tekstowy log.txt
	log.open("log.txt", ios_base::app);
	if (!log.is_open()) {
		cout << "Nie mozna otworzyc pliku log.txt\n";
		cout << "Koniec";
		exit(0);
	}

	cout << "Podaj swoj nick:\n";

	while (!(cin >> nick)) {
		cout << "Bledne dane, wprowadz ponownie\n\n";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}

	log << "Gracz o nicku " << nick << " otworzyl gre\n";
	log.close();



	//Stawianie statkow gracza

	for (int i = 0; i < 5; ++i) {                           
		int x, o, d;
		char y;
		if (i == 0)
			d = 2;
		if (i == 1)
			d = 3;
		if (i == 2)
			d = 3;
		if (i == 3)
			d = 4;
		if(i == 4)
			d = 5;
		SG1[i].setDlugosc(d);
		p1->rysujSwoje(pole1);
		cout << "Postaw statek nr." << i + 1 << " o " << d << " miejscach:\n\n";
		cout << "Podaj orientacje statku:\n\n";
		cout << "0. x o o o\n\n";
		cout << "1. x\n";
		cout << "   o\n";
		cout << "   o\n";
		cout << "   o\n\n";
		while (!(cin >> o)) {
			cout << "Bledne dane, wprowadz ponownie\n\n";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
		cout << "\nPodaj wspolrzedne x i y gornej czesci statku:\n\n";
		do {
			while (!(cin >> y >> x)) {
				cout << "Bledne dane, wprowadz ponownie\n\n";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
			}
		} while (p1->postaw(pole1,&SG1[i], x, y - 'a', o) == 1);

		log.open("log.txt", ios_base::app);
		if (!log.is_open()) {
			cout << "Nie mozna otworzyc pliku log.txt\n";
			cout << "Koniec";
			exit(0);
		}
		log << nick << " postawil ";
		if (o == 0)
			log << "poziomo ";
		else
			log << "pionowo ";
		log << "statek o " << d << " polach i wspolrzednych " << char(y) << x << endl;
		log.close();
	}

	//Stawianie statkow AI (losowanie)

	for (int i = 0; i < 5; ++i) {
		int x, o, d;
		char y;
		if (i == 0)
			d = 5;
		if (i == 1)
			d = 4;
		if (i == 2)
			d = 3;
		if (i == 3)
			d = 3;
		if (i == 4)
			d = 2;

		SG2[i].setDlugosc(d);

		//Postaw statek nr. i + 1  o  d  miejscach
		//Podaj orientacje statku
		//0. x o o o
		//1. x
		//   o
		//   o
		//   o

		o = rand() % 2;

		//Podaj wspolrzedne x i y gornej czesci statku

		do {
			x = rand() % 10;
			y = rand() % 10;
		} while (p2->postaw(pole2, &SG2[i], x, y, o) == 1);

		log.open("log.txt", ios_base::app);
		if (!log.is_open()) {
			cout << "Nie mozna otworzyc pliku log.txt\n";
			cout << "Koniec";
			exit(0);
		}
		log << "AI" << " postawil ";
		if (o == 0)
			log << "poziomo ";
		else
			log << "pionowo ";
		log << "statek o " << d << " polach i wspolrzednych " << char('a' + y) << x << endl;
		log.close();
	}

	// strzelanie

	while (1) {
		cout << "Tura gracza " << nick << endl;
		int x;
		char y;
		do {
			p1->rysujPrzeciwnika(pole2);
			cout << "Podaj wspolrzedne strzalu\n";
			while (!(cin >> y >> x) || x<0 || x>9 || y<'a' || y> 'j') {
				cout << "Bledne dane, wprowadz ponownie\n\n";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
			}
		} while (p1->strzal(pole2, x, y-'a') != 0);

		if (p1->trafienia == 17) {
			cout << nick << " wygrywa\n\n";
			cout << "Koniec\n";

			log.open("log.txt", ios_base::app);
			if (!log.is_open()) {
				cout << "Nie mozna otworzyc pliku log.txt\n";
				cout << "Koniec";
				exit(0);
			}
			log << "Gracz" << nick << "wygral\n";
			log.close();
			exit(0);
		}

		cout << "Tura AI" << endl;
		do {
			x = rand() % 10;
			y = rand() % 10;
		} while (p2->strzal(pole1, x, y) != 0);

		if (p2->trafienia == 17) {
			cout << "AI wygrywa\n\n";
			cout << "Koniec\n";

			log.open("log.txt", ios_base::app);
			if (!log.is_open()) {
				cout << "Nie mozna otworzyc pliku log.txt\n";
				cout << "Koniec";
				exit(0);
			}
			log << "AI wygralo\n";
			log.close();
			exit(0);
		}
		p1->rysujSwoje(pole1);
		cout << "AI oddalo strzal w pole " << char('a' + y) << x << endl << endl;
	}
}