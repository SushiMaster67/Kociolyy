#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <stdio.h>
#include <time.h>
#include "raport.h"

static const char* NAZWY[RODZAJE_BLEDOW] = {
	"Anomalia: proces wylaczony, a wartosc ponad limit",   // BLAD_ANOMALIA = 0
	"Temperatura ponad limit",                             // BLAD_TEMP = 1
	"Cisnienie ponad limit",                               // BLAD_PRESSURE = 2
	"Obecnosc w niedozwolonym polu",                       // BLAD_BRAK_OBECNOSCI = 3
	"Otwarty zawor bezpieczenstwa",                        // BLAD_ZAMKNIETY_ZAWOR = 4
	"Otwarta klapa kotla"                                  // BLAD_ZAMKNIETA_KLAPA = 5
};

static void Czas_na_tekst(time_t t, char* buf, size_t n) {
	struct tm* tmv = localtime(&t);
	strftime(buf, n, "%Y-%m-%d %H:%M:%S", tmv);
}

void Raport_naglowek(FILE* f) {
	fprintf(f, "==============================================================\n");
	fprintf(f, " RAPORT ZDARZEN - proces: wytwarzanie pary technologicznej\n");
	fprintf(f, " Dane zbierane z urzadzen: kociol 1, kociol 2, kociol 3\n");
	fprintf(f, " (temperatura wody, cisnienie pary, grzalki, czujnik strefy,\n");
	fprintf(f, "  zawor bezpieczenstwa, klapa kotla)\n");
	fprintf(f, "==============================================================\n\n");
}

void Raport_start(FILE* f, time_t t, unsigned int ziarno) {
	char buf[32];
	Czas_na_tekst(t, buf, sizeof buf);
	fprintf(f, "Start ukladu: %s (ziarno losowania: %u)\n", buf, ziarno);
	fprintf(f, "Zapis zdarzen: [data godzina] TYP | zrodlo | opis\n");
	fprintf(f, "--------------------------------------------------------------\n");
}

void Raport_cykl(FILE* f, int nr_cyklu, time_t t) {
	char buf[32];
	Czas_na_tekst(t, buf, sizeof buf);
	fprintf(f, "\n##### CYKL %d - start %s #####\n", nr_cyklu, buf);
}

void Raport_stan(FILE* f, time_t t, int id, int z, int na) {
	char buf[32];
	Czas_na_tekst(t, buf, sizeof buf);
	fprintf(f, "[%s] STAN PROCESU | Kociol %d | %s -> %s\n", buf, id,
		z ? "ZALACZONY" : "WYLACZONY", na ? "ZALACZONY" : "WYLACZONY");
}

void Raport_zdarzenie(FILE* f, const Zdarzenia* z, const Kociol* k) {
	char buf[32];
	Czas_na_tekst(z->czas, buf, sizeof buf);
	fprintf(f, "[%s] %s | Kociol %d | %s", buf,
		z->czy_poczatek ? "AWARIA " : "POWROT ", z->id_kotla, NAZWY[z->typ_zdarzenia]);
	if (z->czy_poczatek && z->typ_zdarzenia == BLAD_TEMP)
		fprintf(f, " (temp. %u, limit %u)", k->temp_filtr, k->alarm_temp);
	if (z->czy_poczatek && z->typ_zdarzenia == BLAD_PRESSURE)
		fprintf(f, " (cisn. %u, limit %u)", k->press_filtr, k->alarm_press);
	fprintf(f, z->czy_poczatek ? " - poczatek awarii\n" : " - powrot do poprawnej pracy\n");
}

void Raport_podsumowanie_cyklu(FILE* f, int nr_cyklu, const Kociol kotly[], int ilosc) {
	fprintf(f, "\n--- Podsumowanie po cyklu %d (stan narastajaco) ---\n", nr_cyklu);
	for (int i = 0; i < ilosc; i++) {
		fprintf(f, "Kociol %d: uruchomien procesu: %d | awarii: ", kotly[i].id, kotly[i].uruchomienia);
		for (int o = 0; o < RODZAJE_BLEDOW; o++)
			fprintf(f, "%d%s", kotly[i].bledy[o], o < RODZAJE_BLEDOW - 1 ? "/" : "");
		fprintf(f, "  (anomalia/temp/cisn/strefa/zawor/klapa)\n");
	}
}

void Raport_koniec(FILE* f, time_t t, int ilosc_cykli) {
	char buf[32];
	Czas_na_tekst(t, buf, sizeof buf);
	fprintf(f, "\n==============================================================\n");
	fprintf(f, " KONIEC PROCESU: %s, wykonano cykli: %d\n", buf, ilosc_cykli);
	fprintf(f, "==============================================================\n");
}

void Raport_zbiorcze(FILE* f, const Zdarzenia historia[], int liczba_zdarzen, const Kociol kotly[], int ilosc) {
	int tab[ILOSC_KOTLOW][RODZAJE_BLEDOW] = { 0 };
	int suma_kotla[ILOSC_KOTLOW] = { 0 };
	int razem = 0;

	for (int z = 0; z < liczba_zdarzen; z++)
		if (historia[z].czy_poczatek) {
			tab[historia[z].id_kotla - 1][historia[z].typ_zdarzenia]++;
			suma_kotla[historia[z].id_kotla - 1]++;
			razem++;
		}

	fprintf(f, "\n##### PODSUMOWANIE ZBIORCZE #####\n");
	fprintf(f, "Liczba wszystkich zdarzen awaryjnych: %d\n", razem);
	fprintf(f, "Liczba wpisow w historii (poczatki + powroty): %d\n\n", liczba_zdarzen);

	fprintf(f, "Liczba zdarzen wg typu:\n");
	for (int o = 0; o < RODZAJE_BLEDOW; o++) {
		int s = 0;
		for (int i = 0; i < ilosc; i++) s += tab[i][o];
		fprintf(f, "  %-50s %d\n", NAZWY[o], s);
	}

	fprintf(f, "\nKotly posortowane malejaco wg liczby zdarzen danego typu:\n");
	for (int o = 0; o < RODZAJE_BLEDOW; o++) {
		int kol[ILOSC_KOTLOW];
		for (int i = 0; i < ilosc; i++) kol[i] = i;
		for (int i = 1; i < ilosc; i++) {
			int x = kol[i], j = i - 1;
			while (j >= 0 && tab[kol[j]][o] < tab[x][o]) { kol[j + 1] = kol[j]; j--; }
			kol[j + 1] = x;
		}
		fprintf(f, "  %-50s", NAZWY[o]);
		for (int i = 0; i < ilosc; i++) fprintf(f, " K%d(%d)", kol[i] + 1, tab[kol[i]][o]);
		fprintf(f, "\n");
	}

	int najw = 0;
	for (int i = 1; i < ilosc; i++) if (suma_kotla[i] > suma_kotla[najw]) najw = i;
	fprintf(f, "\nNajwiecej zdarzen generuje: kociol %d (%d zdarzen)\n", najw + 1, suma_kotla[najw]);

	fprintf(f, "\nTemperatura i cisnienie po filtracji (min / srednia / max):\n");
	for (int i = 0; i < ilosc; i++) {
		double st = (double)kotly[i].suma_temp / kotly[i].liczba_probek;
		double sp = (double)kotly[i].suma_press / kotly[i].liczba_probek;
		fprintf(f, "  Kociol %d: temp. %u / %.1f / %u | cisn. %u / %.1f / %u\n", kotly[i].id,
			kotly[i].min_temperature, st, kotly[i].max_temperature,
			kotly[i].min_pressure, sp, kotly[i].max_pressure);
	}
}