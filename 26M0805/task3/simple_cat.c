#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

int main(int argc, char *argv[]){

	int pid = fork();
	char buffer[1000];
	if(pid > 0){
		wait(NULL);
	}
	else if(pid == 0){
		if(argc == 2){
			// read from the file
			int fd = open(argv[1], O_RDONLY);
			if (fd == -1) {
    			perror("open");
    			exit(EXIT_FAILURE);
			}
			int count = read(fd,buffer,1000);
			while(count > 0){

				int writflag = write(STDOUT_FILENO,buffer,count);
				if(writflag == -1){
					perror("write");
					close(fd);
					exit(EXIT_FAILURE);
				}
				count = read(fd,buffer,1000);
			}
			 if (count == -1) {
                perror("read");
            }
			close(fd);

		}
		else if(argc == 1){
			
			int count = read(STDIN_FILENO,buffer,1000);
			int newLine =0;
			while(count > 0 && newLine == 0){
				int written = write(STDOUT_FILENO,buffer,count);
				if(written == -1){
					perror("write");
					
					exit(EXIT_FAILURE);
				}
				for(int  i =0;i<count;i++){
					if(buffer[i] == '\n'){
						newLine = 1;
						break;
					}
				}
				if(newLine == 0)
				count = read(STDIN_FILENO,buffer,1000);

			}
			if (count == -1) {
                perror("read");
            }
			
		}
		else{
			perror("Invalid number of arguments");
			exit(EXIT_FAILURE);
		}
		
	}
	else{
		perror("fork");
		exit(EXIT_FAILURE);
	}
}