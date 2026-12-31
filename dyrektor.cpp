#include<iostream>
#include<sys/types.h>
#include<sys/ipc.h>
#include<sys/msg.h>
#include<sys/shm.h>
#include<ctime>
#include "common.hpp"
#include "utils.hpp"

using namespace std;

int main(int argc, char *argv[]){

time_t czas;
time(&czas);
tm t = {};
char x = ' ';
cout << "Chcesz podac wlasna date [y/n]" << endl;
cin >> x;
while(x != 'y' && x != 'n'){
cout << "Podaj y lub n" << endl;
cin >> x;
}

if(x == 'y'){
	t = podaj_date();
}else{
localtime_r(&czas,&t);
}

if(czy_otwarte(t)){

key_t key_sem = ftok(".",'S');
key_t key_shm = ftok(".",'M');
key_t key_msg = ftok(".",'Q');

if(key_sem == -1 || key_shm == -1 || key_msg == -1){
	cout << "perror(ftok)" << endl;
}

//int id_sem = semget( key_sem, sizeof(int), IPC_CREAT | 0600);
int id_shm = shmget( key_shm, sizeof(MuzeumState), IPC_CREAT | 0600);
int id_msg = msgget( key_msg, IPC_CREAT | 0600);

if( id_shm == -1 ){
	cout << "perror(semget)" << endl;
}
else if( id_shm == -1 ){
	cout << "perror(shmget)" << endl;
}
else if( id_msg == -1 ){
	cout << "perror(msgget)" << endl;
}
}else{
	cout << "Muzeum zamknięte" << endl;
}

}
