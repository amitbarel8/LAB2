#include <unistd.h>
#include <stdio.h>
#include <linux/limits.h>
#include <string.h>
#include <sys/wait.h>
#include "LineParser.h"
#include <signal.h> // amit added

// amit added
// checking if the command is one of the signal commands
int getSignalCommand(const char *cmd) {
    if (strcmp(cmd, "blast") == 0) return 1;
    if (strcmp(cmd, "zzzz") == 0)  return 2;
    if (strcmp(cmd, "kuku") == 0)  return 3;
    return 0;
}
void execute(cmdLine *pCmdLine) {

    if (strcmp(pCmdLine->arguments[0], "cd") == 0) {
        if (pCmdLine->argCount < 2) {
            fprintf(stderr, "cd: missing argument\n");
        } else if (chdir(pCmdLine->arguments[1]) == -1) {
            perror("cd failed");
        }
        freeCmdLines(pCmdLine);
        return;
    }

    /* --- Task 3: Signal Commands --- */
    // checking if the command is one of the signal commands (blast=1, zzzz=2, kuku=3)
    int legal_command = getSignalCommand(pCmdLine->arguments[0]);
    
    if(legal_command > 0){
        if (pCmdLine->argCount < 2) {
            // if no PID provided we cant assign the signal
             fprintf(stderr, "Error: PID required\n");
        } else {
            // str -> ascii to int
            pid_t pid = atoi(pCmdLine->arguments[1]);
            
            switch (legal_command) {
                case 1: // blast
                    // sending SIGINT to the process
                    if (kill(pid, SIGINT) == -1) {
                        perror("blast failed");
                    }
                    break;

                case 2: // zzzz
                    // sending SIGSTOP to the process
                    if (kill(pid, SIGSTOP) == -1) {
                        perror("zzzz failed");
                    }
                    break;

                case 3: // kuku
                    // sending SIGCONT to the process
                    if (kill(pid, SIGCONT) == -1) {
                        perror("kuku failed");
                    }
                    break;
            }
        }
        
        freeCmdLines(pCmdLine);
        return;
    }
    /* --- End of Task 3 --- */



    pid_t pid = fork();

    // DEBUG
    fprintf(stderr, "PID: %d\n", pid);
    fprintf(stderr, "Executing command: %s\n", pCmdLine->arguments[0]);

    if (pid < 0) {
        perror("fork failed");
        freeCmdLines(pCmdLine);
        return;
    }

    else if (pid == 0) {         // CHILD
        execvp(pCmdLine->arguments[0], pCmdLine->arguments);
        perror("execvp failed");
        _exit(1);               // IMPORTANT!
    }

    else {                      // PARENT
        if (pCmdLine->blocking) {
            waitpid(pid, NULL, 0);
        }
        freeCmdLines(pCmdLine);
    }
}

int main(int argc, char **argv) {
    while (1) {
        char cwd[PATH_MAX];
        getcwd(cwd, sizeof(cwd));
        printf("%s> ", cwd);

        char input[2048];
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "quit\n") == 0)
            break;

        cmdLine *cmd = parseCmdLines(input);
        if (!cmd)
            continue;

        execute(cmd);
    }

    return 0;
}
