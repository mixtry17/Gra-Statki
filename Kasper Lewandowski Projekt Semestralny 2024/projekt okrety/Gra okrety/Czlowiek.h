#pragma once
#include "Gracz.h"
#include "Statek.h"

class Czlowiek : public Gracz {
public:

	Czlowiek();

	void rysujSwoje(Pole p[][10]);           // rysowanie pola z pokazanymi statkami (p - tablica dwuwymiarowa typu Pole)

	void rysujPrzeciwnika(Pole p[][10]);     // rysowanie pola z ukrytymi statkami (p - tablica dwuwymiarowa typu Pole)

	int strzal(Pole p[][10], int x, int y);  // stawianie statku na polu (p - tablica dwuwymiarowa typu Pole, *s - wskaznik do wstawianego statku, sx - wsp. x, sy - wsp. y, o - orientacja statku)

	int postaw(Pole p[][10], Statek *s, int sx, int sy, bool o);  // oddanie strzalu (p - pole na ktore jest oddawany strzal, x - wsp. x, y - wsp. y)
};

