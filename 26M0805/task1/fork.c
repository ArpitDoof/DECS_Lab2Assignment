#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
int main(){

	int pid = fork();
	int childpid;
	if(pid > 0){
		if (pid > 0) {
    printf("Parent process %d , child PID: %d\n", getpid(), pid);
    }   

	
	else if(pid == 0){
		childpid = getpid();
		printf("Child process %d , ", getpid());
		printf("parent PID: %d", getppid());

	}
	else{
		printf("Error occured");
	}
}


//Parent process 45780 , child PID: 45781
//Child process 45781 , parent PID: 45780