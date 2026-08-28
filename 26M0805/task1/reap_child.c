#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
int main(){

	int pid = fork();
	if(pid > 0){
		printf("parent process will print its PID after 2 seconds	");
		sleep(2);
		printf("%d\n",getpid());

	}
	else if(pid == 0){
		printf("This is child process %d\n", getpid());
		printf("PID of parent process %d\n", getppid());

	}
	else{
		printf("Error occured");
	}
}

