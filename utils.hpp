
#pragma once
#include<ctime>

int cena_biletu(int wiek, bool czy_eog);
tm muzeum_koniec(const tm& data);
bool between(int nr,int start, int end);
bool czy_otwarte(const tm& czas);
tm podaj_date();
