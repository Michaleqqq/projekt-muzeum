#include <iostream>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <unistd.h>
#include "utils.hpp"
#include "common.hpp"

using namespace std;

int main(int argc, char* argv[]){

Muzeum *muzeum;
Komunikat kom{};
int kasa = 0;
key_t key_sem = ftok(".",'S');
if(key_sem == -1){perror("key_sem");exit(EXIT_FAILURE);}
key_t key_msg = ftok(".",'Q');
if(key_msg == -1){perror("key_msg");exit(EXIT_FAILURE);}
key_t key_shm = ftok(".",'M');
if(key_shm == -1){perror("key_shm");exit(EXIT_FAILURE);}

int sem_id = semget(key_sem, 0, 0600);
if(sem_id == -1){perror("sem_id"), exit(EXIT_FAILURE);}
int msg_id = msgget(key_msg,0600);
if(msg_id == -1){perror("msg_id"); exit(EXIT_FAILURE);}
int shm_id = shmget(key_shm, 0, 0600);
if(shm_id == -1){perror("shm_id"); exit(EXIT_FAILURE);}

muzeum = static_cast<Muzeum*>(shmat(shm_id, 0, 1));
if(muzeum == (void*)muzeum){perror("shmat");exit(EXIT_FAILURE);}

while(true){
	msgrcv(msg_id, &kom, sizeof(Komunikat) - sizeof(long), 1, 0);
	bool czy_moze_wejsc = 0;
	kom.mtype = kom.id;
	if(czy_moze_wejsc){
		kasa += cena_biletu( kom.wiek, kom.czy_eog);
		kom.czy_moze_wejsc = 1;
		cout << "kasjer pid: " << getpid() << " wpuscil pid: " << kom.id << " stan kasy: " << kasa << endl;
		}
	msgsnd(msg_id,&kom, sizeof(Komunikat) - sizeof(long),0);
	}
}
