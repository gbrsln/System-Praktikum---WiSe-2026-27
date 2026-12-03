#ifndef SYSPRAK_CLIENT_H
#define SYSPRAK_CLIENT_H

#include <stddef.h>
#include <stdio.h>

#define GAMEKINDNAME "Reversi"

/* Für make mock mit -D überschreibbar. */
#ifndef PORTNUMBER
#define PORTNUMBER 1357
#endif

#ifndef HOSTNAME
#define HOSTNAME "sysprak.priv.lab.nm.ifi.lmu.de"
#endif

/* args.c */
#define GAME_ID_LENGTH 13
#define NO_PLAYER_REQUESTED 0

typedef struct {
    char gameId[GAME_ID_LENGTH + 1];
    int requestedPlayerNumber;
} CommandLineArguments;

/* Gibt 0 zurück, bei ungültigen Argumenten eine Fehlermeldung auf stderr und -1. */
int parseCommandLineArguments(int argc, char *argv[], CommandLineArguments *arguments);

void printUsage(const char *programName);

/* connection.c */
int connectToGameserver(void);

/* Zeilenpuffer.c */
int readLine(int socket_fd, char *buffer, size_t size);

/* performConnection.c */
int sendLine(int sockfd, const char *line);
int performConnection(int sockfd, const char *gameId);

#include <time.h>

#define DEBUG_LOG(...) do { \
    time_t jetzt = time(NULL); \
    struct tm *zeit = localtime (&jetzt); \
    char zeitstempel [20]; \
    strftime(zeitstempel, sizeof(zeitstempel), "%H:%M:%S", zeit); \
    fprintf(stderr, "[DEBUG] "); \
    fprintf(stderr, __VA_ARGS__); \
    fprintf(stderr, "\n"); \
} while (0)

#endif

/*
 * Protokoll des Gameservers
 *
 * Getesteter Gameserver: Version 2.3
 *
 * Zuordnung der Spielernummern:
 * -p 1 -> PLAYER 0
 * -p 2 -> PLAYER 1
 *
 * Beide PLAYER-Nummern wurden am Server getestet.
 * Die Umsetzung der Parameterzuordnung im Client
 * muss noch getestet werden.
 *
 * Spielfarben bei den getesteten Standardeinstellungen:
 * Spieler 0: Schwarz (B)
 * Spieler 1: Weiß (W)
 *
 * Koordinatensystem des Spielfeldes (8x8):
 * - Spalten: A bis H, von links nach rechts.
 * - Zeilen: 1 bis 8, von unten nach oben.
 * - Übertragungsreihenfolge der Zeilen: 8 bis 1.
 *
 * A8 = obere linke Ecke
 * H8 = obere rechte Ecke
 * A1 = untere linke Ecke
 * H1 = untere rechte Ecke
 *
 * Darstellung der Spielfelder:
 * B = Schwarzer Spielstein
 * W = Weißer Spielstein
 * * = Unbesetztes Feld
 *
 * Protokollverhalten:
 * Auf WAIT muss der Client mit OKWAIT antworten.
 * Nach ENDFIELD innerhalb einer MOVE-Sequenz
 * muss der Client sofort THINKING senden.
 *
 * MOVE gibt die maximale Zugzeit in Millisekunden an.
 * Beim Servertest betrug diese 3000 Millisekunden.
 */