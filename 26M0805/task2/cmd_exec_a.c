#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(){
	printf("PID : %d",getpid());
	char *args[] = {"ls","-l",NULL};
	execvp("ls",args);
	perror("execvp failed");
	exit(EXIT_FAILURE);

}