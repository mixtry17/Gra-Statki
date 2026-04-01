#pragma once
#include "Pole.h"

class Gracz {
public:

	int trafienia;               // ilosc trafionych strzalow

	virtual void rysujSwoje(Pole p[][10]) = 0;      // rysowanie pola z pokazanymi statkami (p - tablica dwuwymiarowa typu Pole)

	virtual void rysujPrzeciwnika(Pole p[][10]) = 0; // rysowanie pola z ukrytymi statkami (p - tablica dwuwymiarowa typu Pole)

	virtual int postaw(Pole p[][10], Statek *s, int sx, int sy, bool o) = 0; // stawianie statku na polu (p - tablica dwuwymiarowa typu Pole, *s - wskaznik do wstawianego statku, sx - wsp. x, sy - wsp. y, o - orientacja statku)

	virtual int strzal(Pole p[][10], int x, int y) = 0; // oddanie strzalu (p - pole na ktore jest oddawany strzal, x - wsp. x, y - wsp. y)


	Gracz();
};

