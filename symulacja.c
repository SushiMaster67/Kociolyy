#include <stdio.h>
#include <stdlib.h>
#include "symulacja.h"

void Zmien_stan_procesu(Kociol* k, int nowy_stan, int ilosc_kotlow) {
	for (int i = 0; i < ilosc_kotlow; i++) {
		kotly[i].prev_proces_status = kotly[i].process_status;
		kotly[i].process_status = nowy_stan;
		kotly[i].heater.status = nowy_stan;



	}





}









