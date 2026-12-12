#pragma once 
#include "kociol.h"
#include <time.h>

void Zmien_stan_procesu(Kociol* k, int nowy stan, int ilosc_kotlow);
void Sprawdz_Zdarzenie(Kociol* k, Zdarzenia historia[], int* liczba_zdarzen, time_t czas_sym);
void Zamknij_zdarzenia(Kociol* k, Zdarzenia historia[], int* liczba_zdarzen, time_t czas_sym);
void Losuj_plan_czujnikow(int ilosc_kotlow);
void Symuluj_czujniki(Kocioł* k, int krok);









