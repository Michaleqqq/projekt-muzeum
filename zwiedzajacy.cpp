#include<iostream>
#include<cstdlib>
#include<ctime>
#include"common.hpp"
#include"utils.hpp"
#include<unistd.h>
#include<sys/types.h>
#include<sys/msg.h>
#include<sys/ipc.h>

using namespace std;

int main(int argc, char *argv[]){

Komunikat kom{};
srand(time(nullptr) ^ getpid());
int wiek = (rand()%100)+1;
//bool ma_d = 0;
bool czy_eog = ((rand()%100)+1 < 90) ? true : false;
bool czy_rezerwacja = 0;

kom.wiek = wiek;
kom.czy_eog = czy_eog;
kom.czy_rezerwacja = czy_rezerwacja;
kom.mtype = 1;
kom.id = getpid();

key_t key_msg = ftok(".",'Q');

if(key_msg == -1){
	cout << "perror(key_msg_zwiedzający)" << endl;
}

int id_msg = msgget(key_msg, 0600);

msgsnd(id_msg, &kom, sizeof(Komunikat) - sizeof(long), 0);

msgrcv(id_msg, &kom, sizeof(Komunikat) - sizeof(long), getpid(), 0);

if(kom.czy_moze_wejsc == 1){
	cout << "pid: "<< getpid() <<" zwiedza" << endl;
}
if(kom.czy_moze_wejsc == 0){
	cout << "pid: "<< getpid() <<" idzie do domu" << endl;
}


//if( rand() % 100 < 10){
//	ma_d = 1;
//}



}
