#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{

	char buffer[100];
	int running = 1;

	while (running)
	{

		printf("myshell> ");
	
		fgets(buffer, sizeof(buffer), stdin);
	
		char *token = strtok(buffer," ");
		

		while (token != NULL)
		{
		
			
			token = strtok(NULL, " ");
			
		}
		
		pid_t pid = fork();

		if (pid == 0)
		{
			//child process
			char *args[] = {"ls", NULL};
			execvp("ls",args);
		}
		else if (pid >0)
		{
			//parent process waits for child
			waitpid(pid, NULL, 0);
		}
		else
		{
			printf("Fork failed\n");
		}
	}


return 0;
}
