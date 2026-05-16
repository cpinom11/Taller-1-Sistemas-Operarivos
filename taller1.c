#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_LINE 1024
#define MAX_ARGS 100

int main() {
    char input[MAX_LINE];
    char *args[MAX_ARGS];
    pid_t pid;

    while (1) {
        printf("Escribe un comando> ");
        fflush(stdout);

        if (fgets(input, MAX_LINE, stdin) == NULL) {
            break; 
        }

        if (strcmp(input, "\n") == 0) {
            continue;
        }
        input[strcspn(input, "\n")] = 0;

        int i = 0;
        args[i] = strtok(input, " ");
        while (args[i] != NULL && i < MAX_ARGS - 1) {
            i++;
            args[i] = strtok(NULL, " ");
        }
        args[i] = NULL; 

        if (strcmp(args[0], "exit") == 0) {
            exit(0); 
        }

        pid = fork(); 

        if (pid == 0) {  
            if (execvp(args[0], args) == -1) {
                printf("Error en el comando\n");
                exit(1); 
            }
        }
        else if (pid > 0) {
            int status;
            waitpid(pid, &status, 0); 
        } 
        else {
            printf("error en fork\n"); 
            exit(1);
        }
    }

    return 0;
}