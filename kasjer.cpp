#include <iostream>
#include <sys/types.h>
#include <sys/ipc.h>


using namespace std;

int main(int argc, char* argv[]){

Komunikat wejscie{};
key_t key_msg = ftok(".",'Q');
if(key_msg == -1){
cout << "perror(key_msg)" <<endl;
exit 23;
}
int msg_id = msgget(key_msg,IPC_PERMS);
if(msg_id == -1){
cout << "perror(msg_id)" << endl;
exit 23;
}

msgrcv(msg_id, &wejscie, sizeof(Komunikat), 1, 0);
bool czy_moze_wejsc = 1;
wejscie.mtype = wejscie.id;
wejscie.cena = czy_moze_wejsc;
msgsnd(msg_id, &wejscie, sizeof(Komunikat), 0);


}
