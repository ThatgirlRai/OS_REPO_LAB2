#include 
#include 
#include 
#include 
#include 

int main() {
    pid_t pid1, pid2;
    srand(time(NULL)); // Seed the random number generator

    // Fork first child process
    pid1 = fork();
    if (pid1 == 0) {
        // Child process 1
        int iterations = rand() % 31; // Random iterations up to 30
        for (int i = 0; i < iterations; i++) {
            printf("Child Pid: %d is going to sleep!\n", getpid());
            sleep(rand() % 11); // Sleep for up to 10 seconds
            printf("Child Pid: %d is awake!\nWhere is my Parent: %d?\n", getpid(), getppid());
        }
        exit(0); // Child process exits
    }

    // Fork second child process
    pid2 = fork();
    if (pid2 == 0) {
        // Child process 2
        int iterations = rand() % 31; // Random iterations up to 30
        for (int i = 0; i < iterations; i++) {
            printf("Child Pid: %d is going to sleep!\n", getpid());
            sleep(rand() % 11); // Sleep for up to 10 seconds
            printf("Child Pid: %d is awake!\nWhere is my Parent: %d?\n", getpid(), getppid());
        }
        exit(0); // Child process exits
    }

    // Parent process
    wait(NULL); // Wait for first child
    printf("Child Pid: %d has completed\n", pid1);
    wait(NULL); // Wait for second child
    printf("Child Pid: %d has completed\n", pid2);

    return 0;
}