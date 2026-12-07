#include <stdio.h>
#include <stdlib.h>
#include "symulacja.h"

void Zmien_stan_procesu(Kociol* k, int nowy_stan, int ilosc_kotlow) {
	for (int i = 0; i < ilosc_kotlow; i++)
	{
		k[i].prev_proces_status = k[i].proces_status;
		if (nowy_stan == 1) 
		{
				if (k[i].zamkniety_zawor == 1 && k[i].zamknieta_klapa == 1 && k[i].brakobecnosci == 1)
				{
					k[i].proces_status = 1;
					if (k[i].prev_proces_status == 0)
					{
						k[i].heater_status = 1;
					}
				}
				else
				{
					k[i].proces_status = 0;
					k[i].heater_status = 0;
				}
			}
		else
		{
			k[i].proces_status = 0;
			k[i].heater_status = 0;
		
		}
		

	}
















