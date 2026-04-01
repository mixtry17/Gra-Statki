#include "Czlowiek.h"
#include <iostream>
#include <fstream>
using namespace std;

Czlowiek::Czlowiek():Gracz() {

};

void Czlowiek:: rysujSwoje(Pole p[][10]) {
	cout << "  a b c d e f g h i j\n";
	cout << "  -------------------\n";
	for (int i = 0; i <= 9; ++i) {
		cout << i << "|";
		for (int j = 0; j <= 9; ++j) {
			if (p[i][j].status == 0) { cout << "o "; }
			if (p[i][j].status == 1) { cout << "p "; }
			if (p[i][j].status == 2) { cout << "s "; }
			if (p[i][j].status == 3) { cout << "x "; }
		}
		cout << endl;
	}
	cout << endl;
}

void Czlowiek::rysujPrzeciwnika(Pole p[][10]) {
	cout << "  a b c d e f g h i j\n";
	cout << "  -------------------\n";
	for (int i = 0; i <= 9; ++i) {
		cout << i << "|";
		for (int j = 0; j <= 9; ++j) {
			if (p[i][j].status == 0) { cout << "o "; }
			if (p[i][j].status == 1) { cout << "p "; }
			if (p[i][j].status == 2) { cout << "o "; }
			if (p[i][j].status == 3) { cout << "x "; }
		}
		cout << endl;
	}
	cout << endl;
}

int Czlowiek::strzal(Pole p[][10], int x, int y) {

	ofstream log;

	if (p[x][y].status == 0) {
		p[x][y].traf();
		cout << "Pudlo\n\n";

		log.open("log.txt", ios_base::app);
		if (!log.is_open()) {
			cout << "Nie mozna otworzyc pliku log.txt\n";
			cout << "Koniec";
			exit(0);
		}
		log << "Gracz oddal strzal w pole " << char('a' + y) << x << ". Pudlo\n";
		log.close();
		return 0;
	}

	else if (p[x][y].status == 1) {
		cout << "Juz oddano strzal w to pole\n\n";
		return 1;
	}

	else if (p[x][y].status == 2) {
		p[x][y].traf();
		trafienia++;
		p[x][y].ptr->uderzenia++;
		if (p[x][y].ptr->uderzenia == p[x][y].ptr->dlugosc) {
			log.open("log.txt", ios_base::app);
			if (!log.is_open()) {
				cout << "Nie mozna otworzyc pliku log.txt\n";
				cout << "Koniec";
				exit(0);
			}
			log << "Gracz oddal strzal w pole " << char('a' + y) << x << ". Trafiony, zatopiony\n";
			log.close();
			cout << "Trafiony, zatopiony\n\nStrzelaj ponownie\n\n";
		}
		else {
			log.open("log.txt", ios_base::app);
			if (!log.is_open()) {
				cout << "Nie mozna otworzyc pliku log.txt\n";
				cout << "Koniec";
				exit(0);
			}
			log << "Gracz oddal strzal w pole " << char('a' + y) << x << ". Trafiony\n";
			log.close();
			cout << "Trafiony\n\nStrzelaj ponownie\n\n";
		}
		return 2;
	}

	else if (p[x][y].status == 3) {
		cout << "Juz oddano strzal w to pole\n\n";
		return 1;
	}

	return 1;
}

int Czlowiek::postaw(Pole p[][10], Statek *s, int sx, int sy, bool o) {
	if (s->dlugosc == 0) {
		cout << "Statek musi miec dlugosc\n";
		return 1;
	}

	else if (sx < 0 || sy < 0 || sx > 9 || sy > 9) {
		cout << "Bledne wspolrzedne\n";
		return 1;
	}

	else if (o == 0) {
		for (int i = 0; i < s->dlugosc; ++i) {
			if (p[sx][sy + i].status == 2) {
				cout << "Statek sie nie zmiesci\nWprowadz dane ponownie\n\n";
				return 1;
			}
		}
		if (sy + s->dlugosc > 10) {
			cout << "Statek sie nie zmiesci\nWprowadz dane ponownie\n\n";
			return 1;
		}
		else {
			s->x = sx;
			s->y = sy;
			s->orientacja = o;
			for (int i = 0; i < s->dlugosc; ++i) {
				p[sx][sy + i].status = 2;
				p[sx][sy + i].ptr = s;
			}
			return 0;
		}
	}

	else if (o == 1) {
		for (int i = 0; i < s->dlugosc; ++i) {
			if (p[sx + i][sy].status == 2) {
				cout << "Statek sie nie zmiesci\nWprowadz dane ponownie\n\n";
				return 1;
			}
		}
		if (sx + s->dlugosc > 10) {
			cout << "Statek sie nie zmiesci\nWprowadz dane ponownie\n\n";
			return 1;
		}
		else {
			s->x = sx;
			s->y = sy;
			s->orientacja = o;
			for (int i = 0; i < s->dlugosc; ++i) {
				p[sx + i][sy].status = 2;
				p[sx + i][sy].ptr = s;
			}
			return 0;
		}
	}
	return 1;
}

