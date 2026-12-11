#include "sysprakClient.h"

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    // Shared Memory erzeugen
    int id = shmget(IPC_PRIVATE, sizeof(int), 0600);

    if (id == -1) {
        perror("shmget");
        return EXIT_FAILURE;
    }

    // Shared Memory anhängen
    void *address = shmat (id, NULL, 0);
     if (address == (void *) -1) {
        perror("shmget");
        removeSharedMemory(&id);
        return EXIT_FAILURE;
    }

    *(int *) address = 42;

    // Kindprozess erzeugen
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");

        detachSharedMemory(&address);
        removeSharedMemory(&id);

        return EXIT_FAILURE;
    }

    // Kindprozess: Connector
    if (pid == 0) {
        printf( "Connector liest: %d\n", *(int *) address);

        return detachSharedMemory(&address) == 0 
        ? EXIT_SUCCESS : EXIT_FAILURE;
    }

    // Elternprozess: Thinker
    int status = 0;
    int result = waitForConnector(pid, &status);

    // CleanUp
    int detached = detachSharedMemory(&address);

    int removed = removeSharedMemory(&id);

    // Fehlerkontrolle
    if (result || detached || removed || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        return EXIT_FAILURE;
    }

    printf("Thinker: CleanUp abgeschlossen.\n");

    return EXIT_SUCCESS;
}
