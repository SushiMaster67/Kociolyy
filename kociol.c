
#include<stdlib.h> //dla rand() w funckji szumu
#include "kociol.h"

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
	}
}
	void Temperature_generator(Kociol* k) {
		switch (k->id) {
		case 1: {
			if (k->heater_status == 1) {
				if (k->temperature + 18 < k->alarm_temp) {
					k->temperature += 18;
				}
				else
				{
					k->temperature -= 20;
					k->heater_status = 0;
				}
				
			}
			else if (k->heater_status == 0) {
				if (k->temperature - 20 > //(temp odbicia dla tego kotla) )
					k->temperature -= 20;
				else 
				{
					k->temperature += 18;
					k->heater_status = 1;
				}
			}
			break;
		}
		case 2: {
			if (k->heater_status == 1) {
				if (k->temperature + 23 < k->alarm_temp) {
					k->temperature += 23;
				}
				else:
				{
					k->temperature -= 20;
					k->heater_status = 0;
				}
				}
			
			else if (k->heater_status == 0) {
				if (k->temperature - 20 > //(temp odbicia dla tego kotla) )
					k->temperature -= 20;
				else {
					k->temperature += 23;
					k->heater_status = 1;
				}
			}
			break;
		}


		case 3: {
			if (k->heater_status == 1) {
				if (k->temperature + 28 < k->alarm_temp) 
					k->temperature += 28;
				else
				{
					k->temperature -= 20;
					k->heater_status = 0;
				}
				}
				else if (k->heater_status == 0) {
				if (k->temperature - 20 > //(temp odbicia dla tego kotla) )
					k->temperature -= 20;
				else {
					k->temperature += 28;
					k->heater_status = 1;
				}
			}

			break;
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
			
			  
			  unsigned int Dodaj_szum( unsigned int sygnal);		// porownamy w main teazniejsza temp oraz do tej fuc nkji i ona zwroci zaszumione ai potem to samo z filtrem wywolamy ja 2 razy w mainie dal pressa i temp 
			{
				
				  float szum = (rand() % 103) - 51; // losowa liczba z zakresu od -51 do 51
				  int wynik = (int)sygnal + szum;
				  if (wynik < 0) wynik = 0;
				  if (wynik > MAKS_ZAKRES_POM) wynik = MAKS_ZAKRES_POM;
				  return (unsigned int)wynik;
			  }
				 

			unsigned int Filtr_szum(unsigned int ostatnie_pomiar[FILTR_POMIARY], unsigned int nowy_pomiar) { // wywolamy ja 2 razy w mainie dal pressa i temp tez
				unsigned int suma = nowy pomiar;					//nowy pomiar wbija do średniej od razu
				for (int i = 0; i < FILTR_POMIARY - 1; i++) {		//
					ostatnie_pomiar[i] = ostatnie_pomiar[i + 1];	//przesuniecie w prawo - stary wypada
					suma += ostatnie_pomiar[i];						//dodajemy do sumy to co w buforze
				}
				ostatnie_pomiar[FILTR_POMIARY - 1] = nowy_pomiar;	//nowy pomiar wbija na koniec bufora
				return suma / FILTR_POMIARY;						//srednia z 3 pomiarow
			  }

/*

w press generator // - wpiszemy tam dane jakos uzaelaniac to wspolczynnikiem przy temp kotla danego czy cso zeby byla ta f kwadratowa czy huj wie







*/
	













