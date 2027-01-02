#include<iostream>
#include<ctime>
#include<cstdlib>
#include"utils.hpp"
#include<cerrno>
#include<cstdio>
#include<sys/sem.h>

using namespace std;

void sem_zwolnij(int sem_id, int sem_nr){

struct sembuf sem = {sem_nr, 1, SEM_UNDO};

	while(semop(sem_id, &sem, 1) == -1){
		if(errno == EINTR) continue;
		perror("sem zwolnij");
		exit(EXIT_FAILURE);
	}
}

void sem_zajmij(int sem_id, int sem_nr){

struct sembuf sem = {sem_nr, -1, SEM_UNDO};

	while(semop(sem_id, &sem, 1) == -1){
		if(errno == EINTR) continue;
		perror("sem zajmij");
		exit(EXIT_FAILURE);
	}

}

int cena_biletu(int wiek, bool czy_eog){

	//dodac obsługe dramowych wieczorów i tp
	if( wiek <= 18){
		return 0;
	}
	else if( wiek <= 26 && czy_eog){
		return 0;
	}else{
		if(czy_eog){
			return 22;
		}else{
			return 32;
		}
	}
}

tm muzeum_koniec(const tm& data){

	tm koniec = data;
	if(data.tm_wday == 1 || data.tm_wday == 4 || data.tm_wday == 6 || data.tm_wday == 0){
		koniec.tm_min = 0;
		koniec.tm_hour = 18;
		koniec.tm_sec = 0;
	}else{
		if(data.tm_wday == 5 && data.tm_mday < 8 && data.tm_mon != 6 && data.tm_mon != 7){
			koniec.tm_min = 45;
			koniec.tm_hour = 21;
			koniec.tm_sec = 0;
		}else{
			koniec.tm_min = 0;
			koniec.tm_hour = 21;
			koniec.tm_sec = 0;
		}
	}
	return koniec;
}

bool between(int nr,int start, int end){
	if(nr >= start && nr <= end){
		return true;
	}else{
		return false;
	}
}

bool czy_otwarte(const tm& czas){
	
	if(czas.tm_wday == 2){
		return false;
	}else if((czas.tm_mday == 1 && ( czas.tm_mon == 0 || czas.tm_mon == 4)) || (czas.tm_mon == 11 && czas.tm_mday == 25)){
		return false;
	}else{
		tm koniec = muzeum_koniec(czas);
		int start_sec = 9 * 3600;
		int koniec_sec = koniec.tm_hour * 3600 + koniec.tm_min * 60 + koniec.tm_sec;
		int aktualna_sec = czas.tm_hour * 3600 + czas.tm_min * 60 + czas.tm_sec;
		return between( aktualna_sec, start_sec, koniec_sec);
	}
}

tm podaj_date(){
        //rok
	tm t{};
	int liczba, dzien, mies;
        cout << "Podaj rok:" << endl;
        if(cin >> liczba && liczba >= 1970 && liczba <= 2100){
                t.tm_year = liczba - 1900;
        }else{ cout << "blad wczytania roku" << endl;exit(11);}
        //mies
        cout << "Podaj miesiac:" << endl;
        if(cin >> liczba && liczba >= 1 && liczba <= 12){
                t.tm_mon = liczba - 1;
                mies = liczba;
        }else{ cout << "blad wczytania miesiaca" << endl;exit(11);}
        //dzien
        cout << "Podaj dzien:" << endl;
        if(cin >> liczba && liczba >= 1 && liczba <= 31){
                t.tm_mday = liczba;
                dzien = liczba;
        }else{ cout << "blad wczytania dnia" << endl;exit(11);}
        //godzina
        cout << "Podaj godzine:" << endl;
        if(cin >> liczba && liczba >= 0 && liczba <= 23){
                t.tm_hour = liczba;
        }else{ cout << "blad wczytania godziny" << endl;exit(11);}
        //min
        cout << "Podaj minute:" << endl;
        if(cin >> liczba && liczba >= 0 && liczba <= 59){
                t.tm_min = liczba;
        }else{ cout << "blad wczytania minuty" << endl;exit(11);}

	t.tm_sec = 0;
	t.tm_isdst = -1;
	if(mktime(&t) == -1){
		cout << "error(mktime)" << endl;
	}

	if(t.tm_mday != dzien || t.tm_mon != mies - 1){
        	cout << "Podana data nie istnieje" << endl;
        	exit(22);
	}
	return t;
}




