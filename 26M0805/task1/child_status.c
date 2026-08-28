#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(){
	int pid = fork();
	if(pid > 0){
		//parent process  
		int status;
		printf("Parent process %d , Child process: %d \n",getpid(),pid);
		wait(&status);
		printf("Child has terminated\n");
		printf("Child terminated with the exit status = %d", WEXITSTATUS(status));


	}
	else if(pid == 0){
		// child process
		printf("Child process %d , Parent process id : %d \n",getpid(),getppid());
		exit(10);

	}
	else{
		printf("Error happened");
	}
}