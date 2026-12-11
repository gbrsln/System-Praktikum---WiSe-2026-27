#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "sysprakClient.h"

int main(int argc, char *argv[])
{
    if (installCleanupSignals() < 0) {
    return EXIT_FAILURE;
    }

    CommandLineArguments arguments;

    /* Kommandozeilenargumente einlesen und überprüfen. */
    if (parseCommandLineArguments(argc, argv, &arguments) < 0) {
        printUsage(argv[0]);
        return EXIT_FAILURE;
    }

    // MS02 Config -Lukas: vorher nur: int sockfd = connectToGameserver();
    /* Konfiguration laden. */
    ClientConfig config;

    if (loadClientConfig(arguments.configFile, &config) < 0) {
    fprintf(stderr, "Fehler beim Laden der Konfiguration.\n");
    return EXIT_FAILURE;
}
    /* Verbindung zum Gameserver herstellen. */
    int sockfd = connectToGameserver(&config);


    if (sockfd < 0) {
        return EXIT_FAILURE;
    }

    /* Prolog mit dem Gameserver durchführen. */
    int result = performConnection(sockfd, arguments.gameId,
                                   arguments.requestedPlayerNumber);

    /* Socket auch bei fehlgeschlagenem Prolog schließen. */
    if (close(sockfd) < 0) {
        perror("close");
        return EXIT_FAILURE;
    }

    /* Überprüfen, ob der Prolog erfolgreich war. */
    if (result < 0) {
        return EXIT_FAILURE;
    }

    printf("Prolog erfolgreich abgeschlossen.\n");

    return EXIT_SUCCESS;
}
