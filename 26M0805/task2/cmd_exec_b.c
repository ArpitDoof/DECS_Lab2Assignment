#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(int argc,char *args[]){

	printf("PID: %d\n",getpid());
	if(argc<2){
		perror("No command entered");
		exit(EXIT_FAILURE);
	}
	execvp(args[1],&args[1]);
	perror("Error happened");
	exit(EXIT_FAILURE);

}