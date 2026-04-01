#include "AI.h"
#include <iostream>
#include <fstream>
using namespace std;

AI::AI():Gracz() {

}

int AI::strzal(Pole p[][10], int x, int y) {

	ofstream log;
	
	if (p[x][y].status == 0) {
		p[x][y].traf();
		cout << "AI oddaje strzal w pole " << char('a' + y) << x << endl << endl;
		cout << "Pudlo\n\n";
		log.open("log.txt", ios_base::app);
		if (!log.is_open()) {
			cout << "Nie mozna otworzyc pliku log.txt\n";
			cout << "Koniec";
			exit(0);
		}
		log << "AI oddal strzal w pole " << char('a' + y) << x << ". Pudlo\n";
		log.close();
		return 0;
	}

	else if (p[x][y].status == 1) {
		return 1;
	}

	else if (p[x][y].status == 2) {
		p[x][y].traf();
		trafienia++;
		p[x][y].ptr->uderzenia++;
		cout << "AI oddaje strzal w pole " << char('a' + y) << x << endl << endl;
		if (p[x][y].ptr->uderzenia == p[x][y].ptr->dlugosc) {
			cout << "Trafiony, zatopiony\n\n";

			log.open("log.txt", ios_base::app);
			if (!log.is_open()) {
				cout << "Nie mozna otworzyc pliku log.txt\n";
				cout << "Koniec";
				exit(0);
			}
			log << "AI oddal strzal w pole " << char('a' + y) << x << ". Trafiony, zatopiony\n";
			log.close();
		}
		else {
			cout << "Trafiony\n\n";
			log.open("log.txt", ios_base::app);
			if (!log.is_open()) {
				cout << "Nie mozna otworzyc pliku log.txt\n";
				cout << "Koniec";
				exit(0);
			}
			log << "AI oddal strzal w pole " << char('a' + y) << x << ". Trafiony\n";
			log.close();
		}
		return 2;
	}

	else if (p[x][y].status == 3) {
		return 1;
	}

	return 1;
}

int AI::postaw(Pole p[][10], Statek *s, int sx, int sy, bool o) {
	if (s->dlugosc == 0) {
		cout << "Statek musi miec dlugosc\n";
		return 1;
	}

	else if (sx < 0 || sy < 0 || sx > 9 || sy > 9) {
		return 1;
	}

	else if (o == 0) {
		for (int i = 0; i < s->dlugosc; ++i) {
			if (p[sx][sy + i].status == 2) {
				return 1;
			}
		}
		if (sy + s->dlugosc > 10) {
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
				return 1;
			}
		}
		if (sx + s->dlugosc > 10) {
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

 void AI::rysujSwoje(Pole p[][10]){}

 void AI::rysujPrzeciwnika(Pole p[][10]){}
