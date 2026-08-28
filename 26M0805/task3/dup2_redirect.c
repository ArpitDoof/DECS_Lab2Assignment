#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
int main(){

	int fd = open("dup2.txt", O_RDWR | O_CREAT, 0644);
	dup2(fd,STDOUT_FILENO);
	printf("Hi there, Welcome to cs744.");
	close(fd);
	


}