#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(){

	char buffer[100];
	int readfd = dup(STDIN_FILENO);
	if(readfd == -1){
		perror("Error");
		exit(EXIT_FAILURE);
	}
	int writefd = dup(STDOUT_FILENO);
	if(writefd == -1){
		perror("Error");
		exit(EXIT_FAILURE);
	}
	int count = read(readfd,buffer,100);
	while(count>0){
		
		int written  = write(writefd,buffer,count);
		if(written == -1){
			perror("Error");
			exit(EXIT_FAILURE);
		}
		count = read(readfd,buffer,100);
	}
	if(count == -1)perror("Error due to std_in");
	if(close(readfd) == -1){
		perror("Error");
		exit(EXIT_FAILURE);
	}	
	
	if(close(writefd)==-1){
		perror("Error");
		exit(EXIT_FAILURE);
	}
	return 0;


}