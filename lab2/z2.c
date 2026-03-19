#include <stdio.h>

int main(int argc, char* argv[]){

if (argc == 1){
	printf("Nie wprowadzono argumentu\n");
	return 1;
}
else{
	for(int i=1; i<argc; i++) //pierwszy argument to jest nazwa programu dlatego go omijamy
		printf("Witaj %s\n", argv[i]);
}	
return 0;
}
