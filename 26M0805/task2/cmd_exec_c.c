#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(int argc,char *args[]){
	int pid = fork();
	if(pid > 0){
		wait(NULL);
		printf("Child process terminated succesfully");
	}
	else if(pid == 0){
		printf("Parent PID : %d \n Child PID : %d",getppid(),getpid());
		if(argc < 2){
			perror("Error happened");
			exit(EXIT_FAILURE);
		}
		execvp(args[1],&args[1]);
		printf("Invalid Command");
		exit(EXIT_FAILURE);

	}
	else{
		printf("Error");
	}
}