#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char **argv) {
    int pipefd[2];
    pid_t pid;
    char buffer[2048];

    // as instructions, we expect a message as a command line argument as we need to send argc[1] through the pipe
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <message>\n", argv[0]);
        exit(1);
    }

    // creating the pipe
    if (pipe(pipefd) == -1) {
        perror("pipe failed");
        exit(1);
    }

    // creating the child process
    pid = fork();
    
    // failure check fork
    if (pid == -1) {
        perror("fork failed");
        exit(1);
    }

    if (pid == 0) {
        
        // the child process (Writer) as instructions we need to close the reaing end of the pipe
        close(pipefd[0]);

        // writing the message to the pipe
        write(pipefd[1], argv[1], strlen(argv[1]));
        
        // after writing we close the writing end and exit to rework the parent process
        close(pipefd[1]);
        _exit(0);

    } else {
        
        // the parent process (Reader) as instructions we need to close the writing end of the pipe
        close(pipefd[1]);

        // reading the message from the pipe
        ssize_t nbytes = read(pipefd[0], buffer, sizeof(buffer) - 1);
        
        if (nbytes > 0) {
            // we need to add a null terminator to make it a valid string
            buffer[nbytes] = '\0';
            printf("%s\n", buffer);
        }

        // closing the reading end and waiting for the child process to finish
        close(pipefd[0]);
        // making sure the child process has finished
        wait(NULL);
    }

    return 0;
}