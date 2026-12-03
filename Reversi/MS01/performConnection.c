#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <stddef.h>
#include <errno.h>

int readLine(int sockfd, char *line, size_t capacity);
int sendLine(int sockfd, const char *line)
{
    size_t length = strlen(line);
    size_t totalSent = 0;

    while (totalSent < length) {

        ssize_t n = send(sockfd, line + totalSent,
                         length - totalSent, MSG_NOSIGNAL);

        if (n < 0 && errno == EINTR)
            continue;

        if (n < 0) {
            perror("Fehler beim Senden");
            return -1;
        }

        if (n == 0) {
            fprintf(stderr, "Nachricht konnte nicht vollständig gesendet werden.\n");
            return -1;
        }

        totalSent += n;
    }

    return 0;
}

/* Auch mitten im Prolog kann der Server mit einer Fehlerzeile antworten. */
static int readPositiveLine(int sockfd, char *line, size_t capacity)
{
    if (readLine(sockfd, line, capacity) < 0) {
        fprintf(stderr, "Serverzeile konnte nicht gelesen werden.\n");
        return -1;
    }
    if (strncmp(line, "+ ", 2) != 0) {
        fprintf(stderr, "Unerwartete Serverantwort: %s\n", line);
        return -1;
    }
    return 0;
}

int performConnection(int sockfd, const char *gameId)
{
    char line[4096];
    char version[32];
    char command[sizeof "ID 1234567890123\n"];
    int ownPlayer, total, otherPlayer, ready;
    int end = 0;
    int nameStart;

    /* Game-ID wurde bereits von -g geprüft. */
    snprintf(command, sizeof command, "ID %s\n", gameId);

    /* Antworten auf Clientversion ohne 'v'. */
    if (readPositiveLine(sockfd, line, sizeof line) < 0)
        return -1;

    if (sscanf(line, "+ MNM Gameserver %31s accepting connections%n",
               version, &end) != 1 || end == 0 || line[end] != '\0') {
        fprintf(stderr, "Ungültige Gameserver-Begrüßung: %s\n", line);
        return -1;
    }
    printf("Gameserver-Version: %s\n", version);

    if (sendLine(sockfd, "VERSION 2.0\n") < 0 ||
        readPositiveLine(sockfd, line, sizeof line) < 0)
        return -1;

    if (strcmp(line, "+ Client version accepted - please send Game-ID to join") != 0) {
        fprintf(stderr, "Versionsbestätigung erwartet, erhalten: %s\n", line);
        return -1;
    }
    puts("Clientversion akzeptiert.");

    /* Die Partie auswählen. Der Spielname folgt in einer eigenen Zeile. */
    if (sendLine(sockfd, command) < 0 ||
        readPositiveLine(sockfd, line, sizeof line) < 0)
        return -1;

    if (strcmp(line, "+ PLAYING Reversi") != 0) {
        fprintf(stderr, "Reversi erwartet, erhalten: %s\n", line);
        return -1;
    }
    puts("Spielart: Reversi");

    if (readPositiveLine(sockfd, line, sizeof line) < 0)
        return -1;
    printf("Spielname: %s\n", line + 2);

    /* MS01 verlangt PLAYER ohne Nummer. Der Server wählt einen freien Platz */
    if (sendLine(sockfd, "PLAYER\n") < 0 ||
        readPositiveLine(sockfd, line, sizeof line) < 0)
        return -1;

    if (sscanf(line, "+ YOU %1d %n", &ownPlayer, &nameStart) != 1 ||
        line[nameStart] == '\0') {
        fprintf(stderr, "Ungültige YOU-Zeile: %s\n", line);
        return -1;
    }
    printf("Eigener Spieler: %d (%s)\n", ownPlayer, line + nameStart);

    if (readPositiveLine(sockfd, line, sizeof line) < 0)
        return -1;

    if (strcmp(line, "+ TOTAL 2") != 0) {
        fprintf(stderr, "TOTAL 2 erwartet, erhalten: %s\n", line);
        return -1;
    }
    sscanf(line, "+ TOTAL %d", &total);
    printf("Spieleranzahl: %d\n", total);

    if (readPositiveLine(sockfd, line, sizeof line) < 0)
        return -1;

    char *status = strrchr(line, ' ');
    if (sscanf(line, "+ %1d %n", &otherPlayer, &nameStart) != 1 ||  /* Gültigkeit der Spieler üerprüfen*/
    (otherPlayer != 0 && otherPlayer != 1) ||
    otherPlayer == ownPlayer ||
    status == NULL ||
    status <= line + nameStart ||
    (strcmp(status + 1, "0") != 0 && strcmp(status + 1, "1") != 0)) {

    fprintf(stderr, "Ungültige Mitspielerzeile: %s\n", line);
    return -1;
    }
    ready = status[1] - '0';
    *status = '\0';
    printf("Spieler %d (%s) ist %s.\n",
           otherPlayer, line + nameStart, ready ? "bereit" : "noch nicht bereit");

    /* Nach ENDPLAYERS ist der Prolog abgeschlossen */
    if (readPositiveLine(sockfd, line, sizeof line) < 0)
        return -1;

    if (strcmp(line, "+ ENDPLAYERS") != 0) {
        fprintf(stderr, "ENDPLAYERS erwartet, erhalten: %s\n", line);
        return -1;
    }
    return 0;
}