
#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


int N = 10;

int main(int argc, char *argv[]){
	
	struct tm *time_s = {0};
	time_t timet;
	
	if(strptime(argv[1],"%d-%m-%y-%T",time_s)==NULL){
		time(&timet);
		time_s = localtime(&timet);
	}
	printf("czas: %d:%d\n", time_s->tm_hour,time_s->tm_min);
}
