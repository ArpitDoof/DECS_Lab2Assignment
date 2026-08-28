#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(){
		int pid1 = fork();
		if(pid1 == 0){
			
			printf("First Child process %d, Parent process : %d \n",getpid(),getppid());
			sleep(5);
			exit(160);
		}
		int pid2 = fork();
		if(pid2==0){

			sleep(2);
			printf("Second Child process %d, Parent process : %d \n",getpid(),getppid());
			exit(64);
		}
		else if(pid2 > 0){
			int status1,status2;

			waitpid(pid1,&status1,0);
			waitpid(pid2,&status2,0);

			printf("First Child Process has terminated \n");
			printf("First Process has exit status %d\n",WEXITSTATUS(status1));
			printf("Second Child Process has terminated \n");
			printf("Second Child  has exit status %d \n",WEXITSTATUS(status2));

		}
		else{
			printf("Error Occured");
		}
	}
