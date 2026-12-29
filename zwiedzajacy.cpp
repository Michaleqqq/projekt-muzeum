#include<iostream>
#include<cstdlib>
#include<ctime>
#include"common.hpp"
#include"utils.hpp"
#include<unistd.h>
#include<sys/types>
#include<sys/msg.h>
#include<sys/ipc.h>

using namespace std;

int main(int argc, char *argv[]){

Komunikat kom;
srand(time(nullptr) ^ getpid());
int wiek = (rand()%100)+1;
//bool ma_d = 0;
bool czy_eog = ((rand()%100)+1 < 90) ? true : false;
//bool czy_rezerwacja = 0;

kom.cena = cena_biletu(wiek, czy_eog);
kom.mtype = 1;
kom.id = getpid();

key_t key_msg = ftok(".",'Q');

if(key_msg == -1){
	cout << "perror(key_msg_zwiedzający)" << endl;
}

int id_msg = msgget(key_msg, IPC_PERMS);

msgsnd(id_msg, &kom, sizeof(Komunikat), 0);

msgrcv(id_msg, &kom, sizeof(Komunikat), getpid(), 0);

//if( rand() % 100 < 10){
//	ma_d = 1;
//}



}
