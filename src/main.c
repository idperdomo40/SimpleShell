#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

void addHistory(char *historyp[], int *historyCounter, char *command);
void freeHistory(char *history[], int historyCounter);
void executeCommand(char **args);

int main(void)
{

	char buffer[100];
	int running = 1;
	
	char *history[10] = {NULL};
	int historyCounter = 0;
	while (running)
	{

		printf("myshell> ");

		fgets(buffer, sizeof(buffer), stdin);

		//removes newLine
		buffer [strcspn(buffer, "\n")] = '\0';

		//history method takes care of memory allocation
		addHistory(history, &historyCounter, buffer);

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


		if (args[0] == NULL)
		{
			continue;
		}


		if (strcmp(args[0], "exit") == 0)
		{

			freeHistory(history, historyCounter);

			running = 0;
			continue;
		}
		else if (strcmp(args[0], "cd") == 0)
		{
			if (args[1] == NULL)
			{
				printf("cd: missing argument\n");
			}
			else if (chdir(args[1]) != 0)
			{
				perror("cd failed");
			}

			continue;
		}

		else if(strcmp(args[0], "history") == 0)
		{
			for (int i = 0; i < historyCounter; i++)
			{
				printf("%d %s\n", i + 1, history[i]);
			}

			continue;
		}
		else
		{
			executeCommand(args);
		}


	}


return 0;
}

void addHistory(char *history[], int *historyCounter, char *command)
{
	if (command[0] == '\0')
	{
		return;
	}

	if (strcmp(command, "history") == 0)
	{
		return;
	}


	if(*historyCounter < 10)
	{
		history[*historyCounter] = malloc(strlen(command) + 1);
		strcpy(history[*historyCounter], command);
		(*historyCounter)++;
	}
	else
	{
		free(history[0]);

		for (int i = 0; i < 9; i++)
		{
			history[i] = history[i + 1];
		}
		history[9] = malloc(strlen(command) + 1);

		strcpy(history[9], command);
	}
}

void freeHistory(char *history[], int historyCounter)
{
	for (int i = 0; i < historyCounter; i++)
	{
		free(history[i]);
	}
}

void executeCommand(char **args)
{
	pid_t pid = fork();

	if (pid == 0)
	{
		//child process

		execvp(args[0], args);
		perror("execvp failed");
		exit(1);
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
