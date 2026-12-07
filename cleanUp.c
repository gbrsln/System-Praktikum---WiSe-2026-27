#include "cleanUp.h"

#include <stdio.h>
#include <errno.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <unistd.h>

// 1. Shared Memory vom Adressraum trennen
int detachSharedMemory(void **address) {
    if (*address == NULL || *address == (void *) -1) {
        return 0;
    }

    if (shmdt(*address) == -1) {
        perror("shmdt");
        return -1;
    }

    *address = NULL;

    return 0;
}

// 2. Shared-Memory-Segment entfernen
int removeSharedMemory(int *shmid) {
    if (*shmid < 0) {
        return 0;
    }

    if (shmctl(*shmid, IPC_RMID, NULL) == -1) {
        perror("shmctl");
        return -1;
    }

    *shmid = -1;

    return 0;
}

// 3. FileDescriptor schließen
int closeFileDescriptor(int *fd) {
    if (*fd < 0) {
        return 0;
    }

    int old = *fd;
    *fd = -1;

    if (close(old) == -1) {
        perror("close");
        return -1;
    }
    return 0;
}

// 4. Auf die Terminierung des Connectors warten
int waitForConnector(pid_t pid, int *status) {
    if (pid <= 0) {
        errno = EINVAL;
        return -1;
    }

    pid_t result;

    do {
        result = waitpid(pid, status, 0);
    }

    while (result == -1 && errno == EINTR);

    if (result == -1) {
        perror("waitpid");
        return -1;
    }

    return 0;
}