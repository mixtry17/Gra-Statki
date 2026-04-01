#pragma once
#include "Gracz.h"
#include "Statek.h"

class AI : public Gracz {
public:
	AI();

	int strzal(Pole p[][10], int x, int y);   // rysowanie pola z pokazanymi statkami (p - tablica dwuwymiarowa typu Pole)

	int postaw(Pole p[][10], Statek *s, int sx, int sy, bool o);  // rysowanie pola z ukrytymi statkami (p - tablica dwuwymiarowa typu Pole)

	void rysujSwoje(Pole p[][10]);  // stawianie statku na polu (p - tablica dwuwymiarowa typu Pole, *s - wskaznik do wstawianego statku, sx - wsp. x, sy - wsp. y, o - orientacja statku)

	void rysujPrzeciwnika(Pole p[][10]);  // oddanie strzalu (p - pole na ktore jest oddawany strzal, x - wsp. x, y - wsp. y)

};

