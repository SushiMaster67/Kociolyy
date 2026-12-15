#pragma once

#include<time.h>

#define RODZAJE_BLEDOW 6
#define BLAD_ANOMALIA 0
#define BLAD_TEMP 1
#define BLAD_PRESSURE 2
#define BLAD_BRAK_OBECNOSCI 3
#define BLAD_ZAMKNIETY_ZAWOR 4
#define BLAD_ZAMKNIETA_KLAPA 5
#define MAKS_ZAKRES_POM 4095
#define FILTR_POMIARY 3
#define TEMP_OTOCZENIA 50
#define ILOSC_KOTLOW 3
#define MAX_ZDARZEN 5000


typedef struct {
	int id;
	int proces_status;
	int prev_proces_status;
	int heater_status;
	unsigned int temperature;
	unsigned int pressure;
	int bledy[RODZAJE_BLEDOW];
	int brakobecnosci;
	int zamkniety_zawor;
	int zamknieta_klapa;
	unsigned int min_pressure;
	unsigned int max_pressure;
	unsigned int min_temperature;
	unsigned int max_temperature;
	unsigned int alarm_temp;
	unsigned int alarm_press;
	unsigned int ostatnie_temp[FILTR_POMIARY];
	unsigned int ostatnie_press[FILTR_POMIARY];
	int prev_czyblad[RODZAJE_BLEDOW];
	unsigned long long suma_temp;
	unsigned long long suma_press;
	int liczba_probek;
	unsigned int temp_szczytowa;
	unsigned int temp_filtr; // ostatnia zaszumiona i przefiltrowana temp
	unsigned int press_filtr; // ostatnie zaszumione i przefiltrowane cisnienie
	int uruchomienia; // liczba uruchomien kotla
} Kociol;
// nazwy funkcji napisane tak aby w (1/0) dla intow,
// wynik '1' oznaczal pozytywna wiadomosc - dana czesc procesu w danym momencie dziala bez bledu :) 67


typedef struct {
	time_t czas;
	int id_kotla;
	int typ_zdarzenia;
	int czy_poczatek;  // (0/1) 0 - koniec zdarzenia, 1 - poczatek zdarzenia
}Zdarzenia;



void Temperature_generator(Kociol* k);
void Pressure_generator(Kociol* k);
void Init_kotlow(Kociol kotly[], int ilosc_kotlow);
void Nowy_cykl(Kociol* k);
void Aktualizacja_statystyk(Kociol* k);
unsigned int Dodaj_szum(unsigned int sygnal);
unsigned int Filtr_szum(unsigned int ostatnie_pomiar[FILTR_POMIARY], unsigned int nowy_pomiar);


