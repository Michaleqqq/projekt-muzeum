
#ifndef COMMON
#define COMMON

enum SemMenu {
SEM_SHM = 0,
SEM_LOG = 1,
SEM_NR = 2
};

struct Muzeum {
	int liczba_osob_w_muzeum = 0;
};

struct Komunikat {

	long mtype;
	int id;
	bool czy_eog;
	bool czy_rezerwacja;
	int wiek;
	int czy_moze_wejsc = 0;

};

const int LIMIT=60;	//limit osób w muzeum
const int N=100;	//liczba generowancyh zwiedzających
const int K=2;		//liczba kas
const int PT=1;		//liczba bramek kontrolnych (skanowanie bagażu i bramka detekcyjna jest liczona jako jedno)

#endif
