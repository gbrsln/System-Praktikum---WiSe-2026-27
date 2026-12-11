#include "sysprakClient.h"
#include "cleanUp.h"
#include <stdlib.h>
#include <sys/types.h>
#include <stdio.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>

int thinker(pid_t connector_pid){

    /*Gültigkeit der Connector-PID prüfen*/
      if (connector_pid <= 0) {
        fprintf(stderr, "Ungültige Connector-PID.\n");
        return EXIT_FAILURE;
    }

    int status;

    /* Auf den Connector warten durch waitForConnector aus cleanUp.c */
    int result = waitForConnector(connector_pid, &status);
    
    /* Fehler beim Warten auf den Connector behandeln. */
   if (result < 0) {
    /* Shutdown angefragt. */
    if (errno == EINTR && cleanupRequested()) {
        printf("Shutdown wurde angefordert.\n");

        /* Beenden des Connector. */
        if (kill(connector_pid, SIGTERM) == -1 && errno != ESRCH) {
            perror("kill");
            return EXIT_FAILURE;
        }

        pid_t waitResult;

        do {
            waitResult = waitpid(connector_pid, &status, 0);
        } while (waitResult == -1 && errno == EINTR);

        if (waitResult == -1) {
            perror("waitpid");
            return EXIT_FAILURE;
        }
    }
    return EXIT_FAILURE;
}

    /* Prüfen, ob der Connector regulär beendet wurde. */
    if(WIFEXITED(status) == 0){
        fprintf(stderr, "Connector wurde nicht regulär beendet.\n");
        return EXIT_FAILURE;
    }

    return WEXITSTATUS(status);
}