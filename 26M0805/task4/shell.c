#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_INPUT_SIZE 1024
#define MAX_TOKEN_SIZE 64
#define MAX_NUM_TOKENS 64

/* Splits the input string into space-separated tokens */
char **tokenize(char *line)
{
    char **tokens = (char **)malloc(MAX_NUM_TOKENS * sizeof(char *));//this is array of tokens
    char *token = (char *)malloc(MAX_TOKEN_SIZE * sizeof(char));//single token to space out so to store in tokens array

    int i, tokenIndex = 0, tokenNo = 0;

    for (i = 0; i < strlen(line); i++)
    {
        char ch = line[i];

        if (ch == ' ' || ch == '\t' || ch == '\n')
        {
            token[tokenIndex] = '\0';

            if (tokenIndex != 0)
            {
                tokens[tokenNo] = (char *)malloc(MAX_TOKEN_SIZE);
                strcpy(tokens[tokenNo], token);
                tokenNo++;
                tokenIndex = 0;
            }
        }
        else
        {
            token[tokenIndex++] = ch;
        }
    }

    free(token);
    tokens[tokenNo] = NULL;

    return tokens;
}

int main()
{
    char line[MAX_INPUT_SIZE];
    char **tokens;
    int i;

    while (1)
    {   
        int status = 0;
        int finishedpid = 0;
        while((finishedpid = waitpid(-1,&status,WNOHANG)) > 0){
            // andar tabhi aayega if there is some process which has finished running
            if(WIFEXITED(status)){
                int exit_code = WEXITSTATUS(status);
                printf("[background] pid %d done (exit status %d) \n",finishedpid,exit_code);
            }
            

        }
        printf("shell> ");

        if (fgets(line, sizeof(line), stdin) == NULL)
            break;

        char *command = line;
        
        while(command != NULL){
            
            char *separator = strstr(command,"&&");
            if(separator!=NULL){
                separator[0] = '\0';
                separator[1] = '\0';
            }
            tokens = tokenize(command);    
        
        int background = 0;
        for(i = 0;tokens[i]!=NULL;i++){
            if(strcmp(tokens[i],"&") == 0){
                background = 1;
                tokens[i] = NULL;
                break;
            }
        }


        
        if (tokens[0] == NULL)
        {
            /* Ignore empty input */
            free(tokens);
            if( separator == NULL)
                break;

            command = separator + 2;
            continue;
        }

        

        if (strcmp(tokens[0], "exit") == 0)
        {
             /*exit command */
            for(i = 0;tokens[i]!=NULL;i++){
                free(tokens[i]);
            }
            free(tokens);
            exit(EXIT_SUCCESS);
        }

        /*
         * 1. Create a child process using fork().
         * 2. In the child process, execute the command using execvp().
         * 3. If execvp() fails, print an error message and terminate the child.
         * 4. In the parent process, wait for the child to complete.
         */
        int pid = fork();
        
        if(pid == 0){
            for(i = 0;tokens[i]!=NULL;i++){
                if(strcmp(tokens[i],"<")==0){
                    
                    int fd = open(tokens[i+1],O_RDONLY);
                    if(fd==-1){
                        perror("open");
                        exit(EXIT_FAILURE);
                    }
                    int dup2id = dup2(fd,STDIN_FILENO);
                   
                    if(dup2id == -1){
                        perror("dup2");
                        close(fd);
                        exit(EXIT_FAILURE);
                    }

                    close(fd);
                    tokens[i] = NULL;
                    break;

                }
                else if(strcmp(tokens[i],">") == 0){
                    int fd = open(tokens[i+1],  O_WRONLY | O_CREAT | O_TRUNC,0644);
                    if(fd==-1){
                        perror("open");
                        exit(EXIT_FAILURE);
                    }
                    int dupfd = dup2(fd,STDOUT_FILENO);
                    
                    if(dupfd == -1){
                        perror("dup2");
                        close(fd);
                        exit(EXIT_FAILURE);
                    }
                    close(fd);
                    tokens[i] = NULL;
                    break;
                }
                
            
            }
            int check = execvp(tokens[0],tokens);
            if(check == -1){
                perror("execvp");
                exit(EXIT_FAILURE);
            }
        }
        else if(pid > 0){

            if(background == 1){
                printf("[background] started pid : %d \n",pid);
            }
            else{
            int status;
            waitpid(pid,&status,0);
            if(WIFEXITED(status)){
                //child has exited normally then I will come here
                int exit_code = WEXITSTATUS(status);
                printf("Process exited normally with code %d \n",exit_code);

                if(exit_code != 0){
                    // child process mai error aagyi
                    for(i = 0;tokens[i]!=NULL;i++){
                        free(tokens[i]);
                    }
                    free(tokens);
                    break;
                }
            }


            }

        }
        else{
            perror("fork");
            exit(EXIT_FAILURE);
        }
        /* Free allocated memory */
        for (i = 0; tokens[i] != NULL; i++)
            free(tokens[i]);

        free(tokens);

        if(separator==NULL)
            break;
        command = separator + 2;

    }
}

    return 0;
}
