
#include<stdlib.h> //dla rand() w funckji szumu
#include "kociol.h"

static unsigned int losuj_szczyt(const Kociol* k) {
	return (unsigned int)((int)k->alarm_temp + rand() % 351 - 250); // losowa liczba z zakresu od alarm_temp - 250 do alarm_temp + 100
}



void Init_kotlow(Kociol kotly[], int ilosc_kotlow) {
	for (int i = 0; i < ilosc_kotlow; i++) {
		kotly[i] = (Kociol){ 0 };
		kotly[i].id = i + 1;
		kotly[i].proces_status = 0;
		kotly[i].prev_proces_status = 0;
		kotly[i].heater_status = 0;
		kotly[i].temperature = 0;
		kotly[i].pressure = 0;
		kotly[i].min_pressure = 0;
		kotly[i].max_pressure = 0;
		kotly[i].min_temperature = 0;
		kotly[i].max_temperature = 0;
		kotly[i].suma_temp = 0;
		kotly[i].suma_press = 0;
		kotly[i].brakobecnosci = 1;
		kotly[i].zamkniety_zawor = 1;
		kotly[i].zamknieta_klapa = 1;
		kotly[i].temperature = 50;
		kotly[i].pressure = 20;
		kotly[i].min_temperature = MAKS_ZAKRES_POM;
		kotly[i].max_temperature = 1;
		kotly[i].min_pressure = MAKS_ZAKRES_POM;
		kotly[i].max_pressure = 1;
		kotly[i].alarm_temp = 3567 + i * 167;
		kotly[i].alarm_press = 2767 + i * 67;
		kotly[i].temp_szczytowa = losuj_szczyt(&kotly[i]);
	}
}


void Temperature_generator(Kociol* k) {
	unsigned int krok_grz, krok_chlodz;
	unsigned int dolny;

	switch (k->id) {
	case 1: krok_grz = 18; krok_chlodz = 20;
		break;
	case 2: krok_grz = 23; krok_chlodz = 20;
		break;
	case 3: krok_grz = 28; krok_chlodz = 20;
		break;
	default: krok_grz = 18; krok_chlodz = 20;
		break;
	}
	dolny = k->alarm_temp - 700;

	if (k->proces_status == 0) {		//proces wylaczony - kociol stygnie do temp otoczenia
		if (k->temperature > TEMP_OTOCZENIA + krok_chlodz) {
			k->temperature -= krok_chlodz;
		}
		else {
			k->temperature = TEMP_OTOCZENIA;
		}
		return;
	}

	if (k->heater_status == 1) {		//grzanie
		if (k->temperature + krok_grz < k->temp_szczytowa) {
			k->temperature += krok_grz;	//dalej rosnie
		}
		else {
			k->temperature -= krok_chlodz;	//przekroczyla szczytowa - zaczyna spadac
			k->heater_status = 0;				//wylaczamy grzanie
		}
	}
	else if (k->heater_status == 0){
		if (k->temperature > dolny + krok_chlodz) {
			k->temperature -= krok_chlodz;	//dalej spada
		}
		else {
			k->temperature += krok_grz;		//przekroczyla dolny - zaczyna rosnac
			k->heater_status = 1;			//wlaczamy grzanie
			k->temp_szczytowa = losuj_szczyt(k);	//losujemy nowa temp szczytowa
		}
	}
}



void Pressure_generator(Kociol* k) {
	unsigned int dzielnik;

	switch (k->id) {
	case 1: dzielnik = 4400;
		break;
	case 2: dzielnik = 4700;
		break;
	case 3: dzielnik = 5000;
		break;
	default: dzielnik = 4400;
	}



	unsigned int p = (k->temperature * k->temperature) / dzielnik;
	if (p > MAKS_ZAKRES_POM) {
		p = MAKS_ZAKRES_POM;
	}
	k->pressure = p;
}
			  
unsigned int Dodaj_szum( unsigned int sygnal){	// porownamy w main teazniejsza temp oraz do tej fuc nkji i ona zwroci zaszumione ai potem to samo z filtrem wywolamy ja 2 razy w mainie dal pressa i temp 
		
  int szum = (rand() % 103) - 51; // losowa liczba z zakresu od -51 do 51
  int wynik = (int)sygnal + szum;
  if (wynik < 0) wynik = 0;
  if (wynik > MAKS_ZAKRES_POM) wynik = MAKS_ZAKRES_POM;
  return (unsigned int)wynik;
}
				 

unsigned int Filtr_szum(unsigned int ostatnie_pomiar[FILTR_POMIARY], unsigned int nowy_pomiar) { // wywolamy ja 2 razy w mainie dal pressa i temp tez
	unsigned int suma = nowy_pomiar;					//nowy pomiar wbija do średniej od razu
	for (int i = 0; i < FILTR_POMIARY - 1; i++) {		//
		ostatnie_pomiar[i] = ostatnie_pomiar[i + 1];	//przesuniecie w lewo - stary wypada
		suma += ostatnie_pomiar[i];						//dodajemy do sumy to co w buforze
	}
	ostatnie_pomiar[FILTR_POMIARY - 1] = nowy_pomiar;	//nowy pomiar wbija na koniec bufora
	return suma / FILTR_POMIARY;						//srednia z 3 pomiarow
}


void Nowy_cykl(Kociol* k) {
	k->proces_status = 0;
	k->prev_proces_status = 0;
	k->heater_status = 0;
	k->brakobecnosci = 1;
	k->zamkniety_zawor = 1;
	k->zamknieta_klapa = 1;
	k->temperature = TEMP_OTOCZENIA;
	Pressure_generator(k);
	k->temp_filtr = k->temperature;
	k->press_filtr = k->pressure;
	for (int i = 0; i < FILTR_POMIARY; i++) {
		k->ostatnie_temp[i] = k->temperature;
		k->ostatnie_press[i] = k->pressure;
	}
	k->temp_szczytowa = losuj_szczyt(k);
}


void Aktualizacja_statystyk(Kociol* k) {
	if (k->temp_filtr < k->min_temperature) {
		k->min_temperature = k->temp_filtr;
	}
	if (k->temp_filtr > k->max_temperature) {
		k->max_temperature = k->temp_filtr;
	}
	if (k->press_filtr < k->min_pressure) {
		k->min_pressure = k->press_filtr;
	}
	if (k->press_filtr > k->max_pressure) {
		k->max_pressure = k->press_filtr;
	}
	k->suma_temp += k->temp_filtr;
	k->suma_press += k->press_filtr;
	k->liczba_probek++;
}













