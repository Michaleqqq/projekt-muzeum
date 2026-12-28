#include<iostream>
#include<sys/types.h>
#include<sys/ipc.h>


using namespace std;

int main(){

key_t key_sem = ftok(".",'S');
key_t key_shm = ftok(".",'M');
key_t key_msg = ftok(".",'Q');

if(key_sem == -1 || key_shm == -1 || key_msg == -1){
	cout << "perror(ftok)" << endl;
}


}
