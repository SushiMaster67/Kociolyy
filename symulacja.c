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

void Sprawdz_Zdarzenie(Kociol* k, Zdarzenia historia[, int* liczba_zdarzen, time_t czas_sym) {
	int aktualny_blad[RODZAJE_BLEDOW] = { 0 };

	if (k->proces_status == 0 && (k->temp_filtr >= k->alarm_temp || k->press_filtr >= k->alarm_press)) { // proces wylaczony, ale temp lub cisnienie przekroczylo alarm
		aktualny_blad[BLAD_ANOMALIA] = 1;
	}
	if (k->brakobecnosci == 0) {
		aktualny_blad[BLAD_BRAK_OBECNOSCI] = 1;		// brak obecnosci operatora
	}
	if (k->zamkniety_zawor == 0) {
		aktualny_blad[BLAD_ZAMKNIETY_ZAWOR] = 1;	// zamkniety zawor
	}
	if (k->zamknieta_klapa == 0) {
		aktualny_blad[BLAD_ZAMKNIETA_KLAPA] = 1;	// zamknieta klapa
	}
	if (k->temp_filtr >= k->alarm_temp) {			
		aktualny_blad[BLAD_TEMP] = 1;				// przekroczona temp alarmowa
	}
	if (k->press_filtr >= k->alarm_press) {
		aktualny_blad[BLAD_PRESSURE] = 1;			// przekroczone cisnienie alarmowe
	}

	for (int i = 0; i < RODZAJE_BLEDOW; i++) {
		if (aktualny_blad[i] != k->prev_czyblad[i]) {	// wykryto zmiane stanu bledu
			if (aktualny_blad[i] == 1) {				// blad sie pojawil
				k->bledy[i]++;
			}
			if (*liczba_zdarzen < MAX_ZDARZEN) {		// zapis zdarzenia do historii
				historia[*liczba_zdarzen].czas = czas_sym;
				historia[*liczba_zdarzen].id_kotla = k->id;
				historia[*liczba_zdarzen].typ_zdarzenia = i;
				historia[*liczba zdarzen].czy_poczatek = aktualny_blad[i];
				(*liczba_zdarzen)++;
			}
			k->prev_czyblad[i] = aktualny_blad[i];		// aktualizacja poprzedniego stanu bledu
		}
	}
}

void Zamknij_zdarzenia(Kociol* k, Zdarzenia historia[, int* liczba_zdarzen, time_t czas_sym) {
	for (int i = 0; i < RODZAJE_BLEDOW; i++) {
		if (k->prev_czyblad[i] == 1 && *liczba_zdarzen < MAX_ZDARZEN) {
			historia[*liczba_zdarzen].czas = czas_sym;
			historia[*liczba_zdarzen].id_kotla = k->id;
			historia[liczba_zdarzen].typ_zdarzenia = i;
			historia[*liczba_zdarzen].czy_poczatek = 0;
			*(liczba_zdarzen)++;
		}
		k->prev_czyblad[i] = 0;	// reset poprzedniego stanu bledu
	}
}






