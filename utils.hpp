
#pragma once
#include<ctime>

void sem_zwolnij(int sem_id, int sem_nr);
void sem_zajmij(int sem_id, int sem_nr);
int cena_biletu(int wiek, bool czy_eog);
tm muzeum_koniec(const tm& data);
bool between(int nr,int start, int end);
bool czy_otwarte(const tm& czas);
tm podaj_date();
