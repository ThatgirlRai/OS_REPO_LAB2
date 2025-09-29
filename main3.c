#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

int main() {
    pid_t pid1, pid2;
    int status;
  
    srandom(time(NULL));
    

    pid1 = fork();
    
    if (pid1 < 0) {
        perror("First fork failed");
        exit(1);
    } else if (pid1 == 0) {
      
        int iterations = 1 + (random() % 30); 
        int i;
        
        for (i = 0; i < iterations; i++) {
            printf("Child Pid: %d is going to sleep!\n", getpid());
            
            int sleep_time = 1 + (random() % 10); 
            sleep(sleep_time);
            
            printf("Child Pid: %d is awake!\nWhere is my Parent: %d?\n", getpid(), getppid());
        }
        exit(0);
    }
    
    
    pid2 = fork();
    
    if (pid2 < 0) {
        perror("Second fork failed");
        exit(1);
    } else if (pid2 == 0) {
        
        int iterations = 1 + (random() % 30); 
        int i;
        
        for (i = 0; i < iterations; i++) {
            printf("Child Pid: %d is going to sleep!\n", getpid());
            
            int sleep_time = 1 + (random() % 10); 
            sleep(sleep_time);
            
            printf("Child Pid: %d is awake!\nWhere is my Parent: %d?\n", getpid(), getppid());
        }
        exit(0);
    }
    
    
    pid_t completed_pid;
    
    completed_pid = wait(&status);
    printf("Child Pid: %d has completed\n", completed_pid);
    
    completed_pid = wait(&status);
    printf("Child Pid: %d has completed\n", completed_pid);
    
    return 0;
}