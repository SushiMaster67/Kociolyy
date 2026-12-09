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
}

void Sprawdz_Zdarzenie(Kociol* k, Zdarzenia historia[], int* liczba_zdarzen, time_t czas_sym) {
	int aktualny_blad[RODZAJE_BLEDOW] = { 0 };
	if (k->proces_status == 0 && (k->temperature >= k->alarm_temp || k->pressure >= k->alarm_pressure))
	{
		aktualny_blad[BLAD_ANOMALIA] = 1;
	}
	if (k->brak_obecnosci == 1)
	{
		aktualny_blad[BLAD_BRAK_OBECNOSCI] = 1;
	}
	if(k->zamkniety_zawor == 0)
	{
		aktualny_blad[BLAD_ZAMKNIETY_ZAWOR] = 1;
	}
	if (k->zamknieta_klapa == 0)
	{
		aktualny_blad[BLAD_ZAMKNIETA_KLAPA] = 1;
	}
	if (k->temperature >= k->alarm_temp)
	{
		aktualny_blad[BLAD_TEMP] = 1;
	}
	if (k->pressure >= k->alarm_pressure)
	{
		aktualny_blad[BLAD_PRESSURE] = 1;
	}

	for (int o = 0; o < RODZAJE_BLEDOW; o++)
	{
		if (aktualny_blad[o] != k.prev_czyblad[o])
		{
			if (aktualny_blad[o] == 1)
				{
				k->bledy[o]++;
				historia[*liczba_zdarzen].czas = czas_sym;
				historia[*liczba_zdarzen].id_kotla = k->id;
				historia[*liczba_zdarzen].typ_zdarzenia = o;
				historia[*liczba_zdarzen].czy_poczatek = 1;
				(*liczba_zdarzen)++;
			}
			else if (aktualny_blad[o] == 0)
			{
				historia[*liczba_zdarzen].czas = czas_sym;
				historia[*liczba_zdarzen].id_kotla = k->id;
				historia[*liczba_zdarzen].typ_zdarzenia = o;
				historia[*liczba_zdarzen].czy_poczatek = 0;
				(*liczba_zdarzen)++;
			}
			else
			{
				continue;
			}


		}
	/}







