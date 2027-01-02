#include<iostream>
#include<signal.h>
#include<sys/types.h>
#include<sys/ipc.h>
#include<sys/msg.h>
#include<sys/shm.h>
#include<sys/sem.h>
#include<sys/wait.h>
#include<unistd.h>
#include<ctime>
#include<vector>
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

Muzeum* muzeum;
key_t key_sem = ftok(".",'S');
key_t key_shm = ftok(".",'M');
key_t key_msg = ftok(".",'Q');
vector<pid_t> pidy_k;
vector<pid_t> pidy_z;

	if(key_sem == -1 || key_shm == -1 || key_msg == -1){
		cout << "perror(ftok)" << endl;
	}

	int id_sem = semget( key_sem, SEM_NR, IPC_CREAT | 0600);
	if(semctl(id_sem, SEM_SHM, SETVAL, 1) == -1) {perror("semctl");exit(EXIT_FAILURE);}
	int id_shm = shmget( key_shm, sizeof(Muzeum), IPC_CREAT | 0600);
	int id_msg = msgget( key_msg, IPC_CREAT | 0600);
	muzeum = static_cast<Muzeum*>(shmat(id_shm, 0, 1));
	if(muzeum == (void*)-1){perror("shmat");exit(EXIT_FAILURE);}

	if( id_shm == -1 ){
		cout << "perror(semget)" << endl;
	}
	else if( id_shm == -1 ){
		cout << "perror(shmget)" << endl;
	}
	else if( id_msg == -1 ){
		cout << "perror(msgget)" << endl;
	}

	for(int i = 0; i < K; i++){
		pid_t pid = fork();
		switch(pid) {
			case 0:
				execl("./kasjer","kasjer",nullptr);
				perror("execl kasjer");
				_exit(EXIT_FAILURE);
			case -1:
				perror("fork kasjer");
				exit(EXIT_FAILURE);
		}
		pidy_k.push_back(pid);
	}

	for(int i =0; i < N; i++){
		pid_t pid = fork();
		switch(pid){
			case 0:
				execl("./zwiedzajacy", "zwiedzajacy", nullptr);
				perror("execl zwiedzajacy");
				_exit(EXIT_FAILURE);
			case -1:
				perror("fork zwiedzajacy");
				exit(EXIT_FAILURE);

		}
		pidy_z.push_back(pid);
	}

	for(pid_t pid : pidy_z){
		waitpid( pid, nullptr, 0);
	}
	
	for(pid_t pid : pidy_k){
		kill(pid, SIGTERM);
		waitpid(pid, nullptr, 0);
	}

	if (msgctl(id_msg, IPC_RMID, nullptr) == -1) perror("msgctl");
}else{
	cout << "Muzeum zamknięte" << endl;
}

}
