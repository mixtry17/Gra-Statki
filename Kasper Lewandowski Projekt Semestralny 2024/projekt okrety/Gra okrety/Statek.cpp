#include "Statek.h"

#include <iostream>
using namespace std;

Statek::Statek() {
	orientacja = 0;
	x = 0;
	y = 0;
	dlugosc = 0;
	uderzenia = 0;
}

Statek::Statek(int d) {
	orientacja = 0;
	x = 0;
	y = 0;
	dlugosc = d;
	uderzenia = 0;
}

void Statek::setDlugosc(int n) {
	if (n > 0)
		dlugosc = n;
	else
		dlugosc = 0;
}

int Statek::getDlugosc() {
	return dlugosc;
}