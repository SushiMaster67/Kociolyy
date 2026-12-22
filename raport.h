#pragma once
#include <stdio.h>
#include <time.h>
#include "kociol.h"

void Raport_naglowek(FILE* f);
void Raport_start(FILE* f, time_t t, unsigned int ziarno);
void Raport_cykl(FILE* f, int nr_cyklu, time_t t);
void Raport_stan(FILE* f, time_t t, int id, int z, int na);
void Raport_zdarzenie(FILE* f, const Zdarzenia* z, const Kociol* k);
void Raport_podsumowanie_cyklu(FILE* f, int nr_cyklu, const Kociol kotly[], int ilosc);
void Raport_koniec(FILE* f, time_t t, int ilosc_cykli);
void Raport_zbiorcze(FILE* f, const Zdarzenia historia[], int liczba_zdarzen, const Kociol kotly[], int ilosc);