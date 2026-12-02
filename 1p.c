#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

int main()
{
    pid_t pid;

    // Create a new process
    pid = fork();

    if (pid < 0)
    {
        // Fork failed
        printf("Fork failed\n");
        return 1;
    }
    else if (pid == 0)
    {
        // Child process
        printf("Child Process:\n");
        printf("Child PID = %d\n", getpid());

        // Execute ls command
        execlp("ls", "ls", NULL);

        // Runs only if exec fails
        printf("Exec failed\n");
    }
    else
    {
       // Parent process
        printf("Parent Process:\n");
        printf("Parent PID = %d\n", getpid());

        // Wait for child to complete
        wait(NULL);

        printf("Child process completed\n");
    }

    return 0;
}
