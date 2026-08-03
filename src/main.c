#include <stdio.h>

int main(void){

	char buffer[100];
	int running = 1;

	while (running){

	printf("myshell> ");
	
	fgets(buffer, sizeof(buffer), stdin);

	printf("%s", buffer);
	
	}


return 0;
}
