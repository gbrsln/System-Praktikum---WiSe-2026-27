#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "sysprakClient.h"
#include "cleanUp.h"

/*
 * Hauptsegment im aktuellen Prozess vom Adressraum trennen.
 *
 * Diese Funktion entfernt das Segment noch nicht. Das ist wichtig für den
 * Connector, weil Eltern- und Kindprozess dasselbe Hauptsegment verwenden.
 */
static int detachGameSegment(GameData **game)
{
    if (game == NULL || *game == NULL) {
        return 0;
    }

    void *address = *game;

    if (detachSharedMemory(&address) < 0) {
        return -1;
    }

    *game = NULL;
    return 0;
}

/*
 * IDs vor dem Trennen aus dem Hauptsegment kopieren und anschließend
 * Spielersegment und Hauptsegment entfernen.
 *
 * Diese Funktion wird vom Thinker/Elternprozess aufgerufen, nachdem der
 * Connector beendet wurde.
 */
static int cleanupSharedMemory(GameData **game)
{
    if (game == NULL || *game == NULL) {
        return 0;
    }

    int gameSegmentId = (*game)->gameSegmentId;
    int playerSegmentId = (*game)->playerSegmentId;

    int *segmentIds[] = {
        &playerSegmentId,
        &gameSegmentId
    };

    int result = 0;

    if (detachGameSegment(game) < 0) {
        result = -1;
    }

    if (removeRemainingSegments(
            segmentIds,
            sizeof(segmentIds) / sizeof(segmentIds[0])) < 0) {
        result = -1;
    }

    return result;
}

int main(int argc, char *argv[])
{
    CommandLineArguments arguments;

    /* SIGUSR1 für die Prozesskommunikation blockieren. */
    sigset_t signalSet;
    sigemptyset(&signalSet);
    sigaddset(&signalSet, SIGUSR1);

    if (sigprocmask(SIG_BLOCK, &signalSet, NULL) == -1) {
        perror("sigprocmask");
        return EXIT_FAILURE;
    }

    /* Kommandozeilenargumente einlesen und überprüfen. */
    if (parseCommandLineArguments(argc, argv, &arguments) < 0) {
        printUsage(argv[0]);
        return EXIT_FAILURE;
    }

    /* Konfiguration laden. */
    ClientConfig config;

    if (loadClientConfig(arguments.configFile, &config) < 0) {
        fprintf(stderr, "Fehler beim Laden der Konfiguration.\n");
        return EXIT_FAILURE;
    }

    /* Gemeinsames Hauptsegment erstellen. */
    GameData *game = createGameSegment();

    if (game == NULL) {
        fprintf(stderr, "Hauptsegment konnte nicht erstellt werden.\n");
        return EXIT_FAILURE;
    }

    /* Thinker-PID speichern. */
    game->thinkerPid = getpid();

    /* Programm in Thinker und Connector aufteilen. */
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork() fehlgeschlagen");

        if (cleanupSharedMemory(&game) < 0) {
            fprintf(stderr,
                    "Shared Memory konnte nach fork()-Fehler "
                    "nicht vollständig entfernt werden.\n");
        }

        return EXIT_FAILURE;
    }

    /* Thinker beziehungsweise Elternprozess. */
    if (pid > 0) {
        int exitStatus = thinker(pid);

        /*
         * thinker() wartet auf das Ende des Connectors.
         * Danach werden Spielersegment und Hauptsegment entfernt.
         */
        if (cleanupSharedMemory(&game) < 0) {
            fprintf(stderr,
                    "Shared Memory konnte nicht vollständig "
                    "entfernt werden.\n");
            exitStatus = EXIT_FAILURE;
        }

        return exitStatus;
    }

    /* Connector beziehungsweise Kindprozess. */
    game->connectorPid = getpid();

    int exitStatus = EXIT_SUCCESS;

    /* Verbindung zum Gameserver herstellen. */
    int sockfd = connectToGameserver(&config);

    if (sockfd < 0) {
        exitStatus = EXIT_FAILURE;
    } else {
        /* Prolog durchführen und Shared Memory befüllen. */
        int result = performConnection(
            sockfd,
            arguments.gameId,
            arguments.requestedPlayerNumber,
            game
        );

        if (close(sockfd) < 0) {
            perror("close");
            exitStatus = EXIT_FAILURE;
        }

        if (result < 0) {
            exitStatus = EXIT_FAILURE;
        } else if (exitStatus == EXIT_SUCCESS) {
            printf("Prolog erfolgreich abgeschlossen.\n");
        }
    }

    /* Signal an den Thinker senden. */
    if (kill(getppid(), SIGUSR1) == -1) {
        perror("kill");
        exitStatus = EXIT_FAILURE;
    }

    /*
     * Der Connector trennt nur seine eigene Verbindung zum Hauptsegment.
     * Der Thinker entfernt die Segmente nach dem Ende des Connectors.
     */
    if (detachGameSegment(&game) < 0) {
        fprintf(stderr,
                "Connector konnte das Hauptsegment nicht trennen.\n");
        exitStatus = EXIT_FAILURE;
    }

    return exitStatus;
}
