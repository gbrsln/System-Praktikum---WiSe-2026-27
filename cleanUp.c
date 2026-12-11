#define _POSIX_C_SOURCE 202405L

#include "sysprakClient.h"

#include <stdio.h>
#include <errno.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>

// Globales Flag für kontrollierte Programmbeendigung
static volatile sig_atomic_t shutdownRequested = 0;

// 1. Shared Memory vom Adressraum trennen
int detachSharedMemory(void **address) {
    if (address == NULL) {
        errno = EINVAL;
        return -1;
    }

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
    if (shmid == NULL) {
        errno = EINVAL;
        return -1;
    }

    // Bereits entfernte oder nicht erzeugte Segmente ignorieren
    if (*shmid < 0) {
        return 0;
    }

    if (shmctl(*shmid, IPC_RMID, NULL) == -1) {
        perror("shmctl");
        return -1;
    }

    // Verhindert eine erneute Entfernung desselben Segments
    *shmid = -1;

    return 0;
}

// 3. FileDescriptor schließen
int closeDescriptor(int *fd) {
    if (fd == NULL) {
        errno = EINVAL;
        return -1;
    }

    // Bereits geschlossenen Filedescriptor irgnorieren
    if (*fd < 0) {
        return 0;
    }

    int oldFd = *fd;
    *fd = -1;

    if (close(oldFd) == -1) {
        perror("close");
        return -1;
    }

    return 0;
}

// 4. Kompatilibität mit bisherigen Aufrufen
int closeFileDescriptor(int *fd) {
    return closeDescriptor(fd);
}

// 5. Auf die Terminierung des Connectors warten
int waitForConnector(pid_t pid, int *status) {
    if (pid <= 0) {
        errno = EINVAL;
        return -1;
    }

    pid_t result;

    do {
        result = waitpid(pid, status, 0);
    }

    while (result == -1 && errno == EINTR && !shutdownRequested);

    if (result == -1) {
        if (errno != EINTR) {
            perror("waitpid");
        }
        
        return -1;
    }

    return 0;
}

// 6. Signalbehandlung für SIGINT und SIGTERM
static void onShutdown(int sig) {
    (void) sig;
    shutdownRequested = 1;
}

// 7. Signal-Handler installieren
int installCleanupSignals(void) {
    struct sigaction sa = {0};

    sa.sa_handler = onShutdown;
    sa.sa_flags = 0;

    if (sigemptyset(&sa.sa_mask) == -1) {
        perror("sigemptyset");
        return -1;
    }

    // Ctrl-C behandeln
    if (sigaction(SIGINT, &sa, NULL)) {
        perror("sigaction SIGINT");
        return -1;
    }

    // Terminierungsanforderung behandeln
    if (sigaction(SIGTERM, &sa, NULL) == -1) {
        perror("sigaction SIGTERM");
        return -1;
    }

    return 0;
}

// 8. Prüfen, ob Beendigung angefordert wurde
int cleanupRequested(void) {
    return shutdownRequested != 0;
}

// 9. Verbleibende Shared-Memory-Segmente entfernen
int removeRemainingSegments(int *ids[], size_t count) {
    if (ids == NULL && count > 0) {
        errno = EINVAL;
        return -1;
    }

    int result = 0;

    for (size_t i = 0; i < count; i++) {
        if (ids[i] == NULL) {
            continue;
        }

        // Nur noch nicht entfernte Segmente bearbeiten
        if (*ids[i] >= 0) {
            if (removeSharedMemory(ids[i]) == -1) {
                result = -1;
            }
        }
    }
    
    return result;
}
