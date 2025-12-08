#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

/**
 * child_process - Executes the child process logic
 * Performs random iterations with sleep cycles
 */
void child_process() {
    // Seed random generator uniquely per child using PID and time
    srandom(time(NULL) + getpid());
    
    int iterations = 1 + (random() % 30);
    
    for (int i = 0; i < iterations; i++) {
        printf("Child Pid: %d is going to sleep!\n", getpid());
        
        int sleep_time = 1 + (random() % 10);
        sleep(sleep_time);
        
        printf("Child Pid: %d is awake!\nWhere is my Parent: %d?\n", 
               getpid(), getppid());
    }
    
    exit(0);
}

int main() {
    pid_t pid1, pid2;
    int status;
    
    // Seed the random number generator
    srandom(time(NULL));
    
    // Create first child process
    pid1 = fork();
    
    if (pid1 < 0) {
        perror("First fork failed");
        exit(1);
    }
    
    if (pid1 == 0) {
        // First child process
        child_process();
    }
    
    // Parent continues: create second child process
    pid2 = fork();
    
    if (pid2 < 0) {
        perror("Second fork failed");
        exit(1);
    }
    
    if (pid2 == 0) {
        // Second child process
        child_process();
    }
    
    // Parent waits for both children (order not guaranteed)
    pid_t completed_pid;
    
    completed_pid = wait(&status);
    printf("Child Pid: %d has completed\n", completed_pid);
    
    completed_pid = wait(&status);
    printf("Child Pid: %d has completed\n", completed_pid);
    
    return 0;
}