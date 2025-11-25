#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>


    void handler(int sig){

    // first we print the signal received
    printf("\nRecieved Signal : %s\n", strsignal(sig));

	// Reset to default handler
	signal(sig, SIG_DFL);

	// Re-raise the signal
	raise(sig);


    // as instructions, we set the handlers again based on the signal received
	if (sig == SIGTSTP)
	{
		signal(SIGCONT, handler); 
		signal(SIGTSTP, handler); 
	}
	else if (sig == SIGCONT)
	{
		signal(SIGTSTP, handler); 
		signal(SIGCONT, handler);
	}
	else
	{
        // raising based on signal received (SIGINT)
		signal(sig, handler);
	}
}


int main(int argc, char **argv) {
    printf("Starting the program\n");

    signal(SIGINT, handler);
    signal(SIGTSTP, handler);
    signal(SIGCONT, handler);

    while (1) {
        sleep(1);
    }

    return 0;
}