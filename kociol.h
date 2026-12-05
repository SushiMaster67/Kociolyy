#pragma once

#define RODZAJE_BLEDOW 6

#define BLAD_ANOMALIA 0
#define BLAD_TEMP 1
#define BLAD_PRESSURE 2
#define BLAD_BRAK_OBECNOSCI 3
#define BLAD_ZAMKNIETY_ZAWOR 4
#define BLAD_ZAMKNIETA_KLAPA 5




typedef struct {
	int proces_status;
	int heater_status;
	unsigned int temperature;
	unsigned int pressure;
	int bledy[RODZAJE_BLEDOW];
	int brakobecnosci;
	int zamkniety_zawor;
	int zamknieta_klapa;
} Kociol;
// nazwy funkcji napisane tak aby w (1/0),
// wynik '1' oznaczal pozytywna wiadomosc - dana czesc procesu w danym momencie dziala bez bledu :)67







