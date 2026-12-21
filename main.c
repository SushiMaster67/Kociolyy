#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "kociol.h"
#include "symulacja.h"
#include "raport.h"

#define CZAS_SYMULACJI 700	//dlugosc cyklu symulacji w sekundach
#define ILOSC_KOTLOW 3
#define ILOSC_CYKLI 4

static Zdarzenia historia[MAX_ZDARZEN];

int main(int argc, char* argv[]) {
	Kociol kotly[ILOSC_KOTLOW];
	int liczba_zdarzen = 0;
	unsigned int ziarno = (argc > 1) ? (unsigned int)strtoul(argv[1], NULL, 10) : (unsigned int)time(NULL);
	time_t t0 = time(NULL);
	long k_glob = 0;
	int start_procesu[ILOSC_KOTLOW] = { 20, 50, 80 };
	int stop_procesu[ILOSC_KOTLOW];

	srand(ziarno);
	Init_kotlow(kotly, ILOSC_KOTLOW);

	FILE* plik = fopen("raport_zdarzen.txt", "w");
	if (plik == NULL) {
		printf("Nie mozna otworzyc pliku wynikowego\n");
		return 1;
	}
	Raport_naglowek(plik);
	Raport_start(plik, t0, ziarno);

	printf("Ziarno losowania: %u\n\n", ziarno);
	printf("Probki (cykl 1): czysty -> z szumem -> po filtracji\n");
	printf("kociol krok | TEMP: czysta szum filtr | CISN: czyste szum filtr\n");

	for (int cykl = 1; cykl <= ILOSC_CYKLI; cykl++) {
		Raport_cykl(plik, cykl, t0 + k_glob);
		Losuj_plan_czujnikow(ILOSC_KOTLOW);
		for (int i = 0; i < ILOSC_KOTLOW; i++) {
			Nowy_cykl(&kotly[i]);
			stop_procesu[i] = start_procesu[i] + 330 + rand() % 21;
		}

		for (int krok = 0; krok < CZAS_SYMULACJI; krok++) {
			time_t t = t0 + k_glob;

			for (int i = 0; i < ILOSC_KOTLOW; i++) {
				Kociol* k = &kotly[i];

				Symuluj_czujniki(k, krok);
				int chce_pracowac = (krok >= start_procesu[i] && krok < stop_procesu[i]);
				Zmien_stan_procesu(k, chce_pracowac, 1);

				if (k->proces_status != k->prev_proces_status) {
					Raport_stan(plik, t, k->id, k->prev_proces_status, k->proces_status);
					if (k->proces_status == 1) k->uruchomienia++;
				}

				Temperature_generator(k);
				Pressure_generator(k);
				unsigned int t_czysta = k->temperature, p_czyste = k->pressure;
				unsigned int t_szum = Dodaj_szum(t_czysta);
				unsigned int p_szum = Dodaj_szum(p_czyste);
				k->temp_filtr = Filtr_szum(k->ostatnie_temp, t_szum);
				k->press_filtr = Filtr_szum(k->ostatnie_press, p_szum);
				Aktualizacja_statystyk(k);          // <-- uzyj nazwy, ktora masz w kociol.c/.h

				int przed = liczba_zdarzen;
				Sprawdz_Zdarzenie(k, historia, &liczba_zdarzen, t);
				for (int z = przed; z < liczba_zdarzen; z++)
					Raport_zdarzenie(plik, &historia[z], k);

				if (cykl == 1 && krok >= 100 && krok < 112)
					printf("  K%d   %3d  |       %4u  %4u  %4u |       %4u  %4u  %4u\n",
						k->id, krok, t_czysta, t_szum, k->temp_filtr, p_czyste, p_szum, k->press_filtr);
			}
			k_glob++;
		}

		for (int i = 0; i < ILOSC_KOTLOW; i++) {
			int przed = liczba_zdarzen;
			Zamknij_zdarzenia(&kotly[i], historia, &liczba_zdarzen, t0 + k_glob);
			for (int z = przed; z < liczba_zdarzen; z++)
				Raport_zdarzenie(plik, &historia[z], &kotly[i]);
		}
		Raport_podsumowanie_cyklu(plik, cykl, kotly, ILOSC_KOTLOW);
	}

	Raport_koniec(plik, t0 + k_glob, ILOSC_CYKLI);
	Raport_zbiorcze(plik, historia, liczba_zdarzen, kotly, ILOSC_KOTLOW);
	fclose(plik);

	printf("\n");
	Raport_zbiorcze(stdout, historia, liczba_zdarzen, kotly, ILOSC_KOTLOW);
	printf("\nPelny raport zapisano w pliku: raport_zdarzen.txt\n");
	return 0;
}



