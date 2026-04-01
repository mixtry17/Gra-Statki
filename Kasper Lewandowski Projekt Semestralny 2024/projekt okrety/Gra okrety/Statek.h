#pragma once


class Statek {
private:
	friend class Czlowiek;
	friend class AI;
	bool orientacja;     // 0 - poziomo, 1 - pionowo
	int dlugosc;         // okresla na ilu polach lezy statek
	int x;               // wsp. x
	int y;               // wsp. y
public:
	int uderzenia;       // liczba uderzen, ktore otrzymal statek
	Statek();
	Statek(int d);       // d - dlugosc
	void setDlugosc(int n);
	int getDlugosc();
};

