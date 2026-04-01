#pragma once
#include "Statek.h"

class Pole {
public:

	Statek* ptr;      // wskaznik do statku, ktory lezy na polu (jezeli jest statek)

	int status;       // 0 - puste; 1 - puste, trafione; 2 - statek; 3 - statek, trafiony

	void traf();      // zmienia status pola przy trafieniu

	Pole();

};

