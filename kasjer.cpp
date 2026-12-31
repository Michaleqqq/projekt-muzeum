#include <iostream>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include "utils.hpp"
#include "common.hpp"

using namespace std;

int main(int argc, char* argv[]){

Komunikat kom{};
int kasa = 0;
key_t key_msg = ftok(".",'Q');
if(key_msg == -1){
cout << "perror(key_msg)" <<endl;
exit(23);
}
int msg_id = msgget(key_msg,0600);
if(msg_id == -1){
cout << "perror(msg_id)" << endl;
exit(23);
}
while(true){
	msgrcv(msg_id, &kom, sizeof(Komunikat) - sizeof(long), 1, 0);
	bool czy_moze_wejsc = 1;
	kom.mtype = kom.id;
	if(czy_moze_wejsc == 1){
		kasa += cena_biletu( kom.wiek, kom.czy_eog);
		kom.czy_moze_wejsc = 1;
		cout << "kasjer pid: " << getpid() << " wpuscil pid: " << kom.id << " stan kasy: " << kasa << endl;
		}
	msgsnd(msg_id,&kom, sizeof(Komunikat) - sizeof(long),0);
	}
}
