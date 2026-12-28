#include<iostream>
#include<cstdlib>
#include<ctime>

using namespace std;

int main(int argc, char *argv){

srand(time(nullptr) ^ getpid());
int wiek = (rand()%100)+1;
bool ma_d = 0;

if( rand() % 100 ){
	ma_d = 1;
}

}
