/* process_manager.c
 * Simulates a web server creating child processes to handle requests.
 * It creates children with fork(), monitors them, avoids zombie
 * processes by using waitpid(), and kills any child that does not
 * finish in time (unresponsive) using SIGKILL.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

#define NUM_CHILDREN 3

int main() {
    pid_t pids[NUM_CHILDREN];
    int i;

    for (i = 0; i < NUM_CHILDREN; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("fork failed");
            exit(1);
        }
        else if (pid == 0) {
            /* This code runs only in the child process */
            if (i == 1) {
                /* child 1 is made unresponsive on purpose, like a
                   request handler that got stuck in an infinite loop */
                printf("Child %d (PID %d) started and got stuck (unresponsive)\n", i, getpid());
                fflush(stdout);  /* flush now, since this child will be killed
                                    before it exits normally and never gets a
                                    chance to flush its output on its own */
                while (1) {
                    sleep(1);
                }
            } else {
                printf("Child %d (PID %d) started, doing normal work\n", i, getpid());
                fflush(stdout);
                sleep(2);
                printf("Child %d (PID %d) finished work normally\n", i, getpid());
                exit(0);
            }
        }
        else {
            /* parent keeps track of the child pid */
            pids[i] = pid;
        }
    }

    /* parent lets children run for a while before checking on them */
    sleep(4);

    for (i = 0; i < NUM_CHILDREN; i++) {
        int status;
        pid_t result = waitpid(pids[i], &status, WNOHANG);

        if (result == 0) {
            /* 0 means the child is still running, so it is unresponsive */
            printf("Parent: Child %d (PID %d) did not finish in time. Killing it.\n", i, pids[i]);
            kill(pids[i], SIGKILL);
            waitpid(pids[i], &status, 0);  /* reap it so it does not become a zombie */
            printf("Parent: Child %d (PID %d) was terminated and cleaned up.\n", i, pids[i]);
        } else {
            printf("Parent: Child %d (PID %d) already exited on its own.\n", i, pids[i]);
        }
    }

    printf("Parent: Done monitoring all children. No zombie processes left.\n");
    return 0;
}
