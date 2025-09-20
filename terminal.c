#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main() {

    char *args[100];
    char texto[100];
    const char delimiters[] = " \n";
    char s[100];

    
    while(1){
        printf("\n");
        printf("\nagita> ");
        
        int i=0;
        fgets(texto, 100, stdin);
        
        char *token = strtok(texto, delimiters);
        while(token){
            args[i]=token;
            token = strtok(NULL,delimiters);
            i++;
        }
        args[i]= NULL;

        if (strcmp(args[0], "exit") == 0) {
            break;
        }

        if (strcmp(args[0], "cd") == 0) {
            chdir(args[1]);
            continue;
        }


        pid_t child_pid = fork();

        
        if (child_pid == -1) {
            perror("vixi deu erro no fork");
            return 1;
        }

        if (child_pid == 0) {
        
            
            execvp(args[0], args);//ls,ls -l,
            perror("deu ruim no execvp");
            return 1;
            
            
        } else {
            waitpid(child_pid, NULL, 0);
            //printf("processo pai be like: i'm stil hereeee!");
            
        }
    }


    return 0;
}