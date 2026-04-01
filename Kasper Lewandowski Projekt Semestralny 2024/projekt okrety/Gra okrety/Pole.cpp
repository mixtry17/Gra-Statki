#include "Pole.h"
#include <iostream>
using namespace std;

Pole::Pole() {
	status = 0;
	ptr = NULL;
};

void Pole::traf() {
	if (status == 0)
		status = 1;
	if (status == 2)
		status = 3;
}