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

typedef struct {
	int od, koniec_okna;     // okno w ktorym jest prawdopodobienstwo wystapienia zdarzenia
	int dl_min, dl_max;      // jak dlugo trwa min/max
	int prawdop;             // prawdopodobienstwo wystapienia w cyklu [%]
} OknoCzujnika;


// czujniki: 0 = obecnosc w strefie, 1 = zawor, 2 = klapa
//od kiedy moze wystapic, do kiedy moze wystapic, minimalny czas trwania, maksymalny czas trwania, prawdopodobienstwo wystapienia w cyklu [%]
static const OknoCzujnika OKNA[ILOSC_KOTLOW][3] = {
	{ { 80, 250, 10, 30, 60 },{ 150, 300,  8, 20, 40 },{ 250, 380,  5, 15, 30 } },	
	{ { 200, 350, 10, 30, 40 },{ 300, 400,  8, 20, 30 },{ 120, 260, 10, 25, 60 } },
	{ { 300, 420, 10, 30, 50 },{ 160, 300, 10, 25, 60 },{ 100, 200,  8, 20, 40 } }
};	//dlugosc cyklu to 700

static int plan_start[ILOSC_KOTLOW][3];					// start zdarzenia dla kazdego czujnika
static int plan_koniec[ILOSC_KOTLOW][3];				// koniec zdarzenia dla kazdego czujnika

void Losuj_plan_czujnikow(int ilosc_kotlow) {			// losowanie planu zdarzen dla kazdego czujnika w kazdym kotle
	for (int i = 0; i < ilosc_kotlow; i++)
		for (int j = 0; j < 3; j++)
		{
			const OknoCzujnika* okno = &OKNA[i][j];		// pobranie okna dla danego czujnika
			if (rand() % 100 < okno->prawdoprob) {		// sprawdzenie czy zdarzenie wystapi w tym cyklu
				plan_start[i][j] = okno->od + rand() % (okno->koniec_okna - okno->od + 1);							// losowanie startu zdarzenia w oknie
				plan_koniec[i][j] = plan_start[i][j] + okno->dl_min + rand() % (okno->dl_max - okno->dl_min + 1);	// losowanie konca zdarzenia w zakresie dl_min - dl_max
				}
				else{
				plan_start[i][j] = 0;					// brak zdarzenia w tym cyklu
					plan_koniec[i][j] = 0;
				}
			}
		}

void Symuluj_czujniki(Kociol* k, int krok) {										// symulacja zdarzen dla czujnikow w danym kotle
	int i = k->id - 1;
	k->brakobecnosci = !(krok >= plan_start[i][0] && krok < plan_koniec[i][0]);		// brak obecnosci operatora w strefie
	k->zamkniety_zawor = !(krok >= plan_start[i][1] && krok < plan_koniec[i][1]);	// zamkniety zawor
	k->zamknieta_klapa = !(krok >= plan_start[i][2] && krok < plan_koniec[i][2]);	// zamknieta klapa
	}


