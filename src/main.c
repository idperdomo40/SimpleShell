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
		
		//removes newLine 
		buffer [strcspn(buffer, "\n")] = '\0';
		
		//tokenize on space
		char *token = strtok(buffer," ");


		int index = 0;
		char *args[10];  //max number of arguments that the shell can save

		while (token != NULL)
		{
		
			args[index] = token;
			index++;

			token = strtok(NULL, " ");
			
		}
		args[index] = NULL;
		
		pid_t pid = fork();

		if (pid == 0)
		{
			//child process
			
			execvp(args[0], args);
			perror("execvp failed");
			return 1;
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
