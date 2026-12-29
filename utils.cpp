
#include"utils.hpp"

int cena_biletu(int wiek, bool czy_eog){

	//dodac obsługe dramowych wieczorów i tp
	if( wiek <= 18){
		return 0;
	}
	else if( wiek <= 26 && czy_eog){
		return 0;
	}else{
		if(czy_eog){
			return 22;
		}else{
			return 32;
		}
	}
	
}
