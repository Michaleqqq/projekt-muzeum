#include<iostream>
#include<sys/types.h>
#include<sys/ipc.h>
#include "common.h"

using namespace std;

int main(){

key_t key_sem = ftok(".",'S');
key_t key_shm = ftok(".",'M');
key_t key_msg = ftok(".",'Q');

if(key_sem == -1 || key_shm == -1 || key_msg == -1){
	cout << "perror(ftok)" << endl;
}

int id_sem = semget( key_sem, sizeof(int), IPC_CREATE | 0600);
int id_shm = shmget( key_shm, sizeof(MuzeumState), IPC_CREATE | 0600);
int id_msg = msgget( key_shm, IPC_CREATE | 0600);

if( id_sem == -1 ){
	cout << "perror(semget)" << endl;
}
else if( id_shm == -1 ){
	cout << "perror(shmget)" << endl;
}
else if( id_msg == -1 ){
	cout << "perror(msgget)" << endl;
}

}
