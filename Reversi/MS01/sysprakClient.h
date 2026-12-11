#ifndef SYSPRAK_CLIENT_H
#define SYSPRAK_CLIENT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <sys/types.h>
#include <time.h>
#include <stdint.h>
#include <sys/types.h>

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
    char configFile[256]; // MS02 Config -Lukas
} CommandLineArguments;

// MS02 Config -Lukas
typedef struct {
    char hostname[256];
    uint16_t portNumber;
    char gameKindName[64];
} ClientConfig;

int loadClientConfig(const char *filename, ClientConfig *config);

/* Gibt 0 zurück, bei ungültigen Argumenten eine Fehlermeldung auf stderr und -1. */
int parseCommandLineArguments(int argc, char *argv[], CommandLineArguments *arguments);

void printUsage(const char *programName);

/* connection.c */
int connectToGameserver(const ClientConfig *config); // MS02 Config -Lukas: Abgeändert von "int connectToGameserver(void);"

/* Zeilenpuffer.c */
int readLine(int socket_fd, char *buffer, size_t size);

/* thinker.c */
int thinker(pid_t connector_pid);

/* shm.c */
#define GAME_NAME_SIZE 128
#define GAMEKIND_NAME_SIZE 64
#define SERVER_VERSION_SIZE 32
#define PLAYER_NAME_SIZE 128
#define NO_SEGMENT (-1)

typedef struct {
    int gameSegmentId;
    int playerSegmentId;
    char gameName[GAME_NAME_SIZE];
    char gameKindName[GAMEKIND_NAME_SIZE];
    char gameId[GAME_ID_LENGTH + 1];
    char serverVersion[SERVER_VERSION_SIZE];
    int ownPlayerNumber;
    int playerCount;
    pid_t thinkerPid;
    pid_t connectorPid;
} GameData;

/* performConnection.c */
int sendLine(int sockfd, const char *line);
int performConnection(int sockfd, const char *gameId,
                      int requestedPlayerNumber, GameData *game);
                      
typedef struct {
    int playerNumber;
    char playerName[PLAYER_NAME_SIZE];
    bool isReady;
} PlayerData;

/* Vor fork() aufrufen, damit beide Prozesse angehängt sind. Gibt bei Fehler NULL zurück. */
GameData *createGameSegment(void);

/* Nach TOTAL aufrufen. Setzt Spieleranzahl und Kennung im Hauptsegment, NULL bei Fehler. */
PlayerData *createPlayerSegment(GameData *game, int playerCount);

/* Für den Thinker, nur lesend. Entfernt das Segment gleich (IPC_RMID), es bleibt bis zum letzten shmdt.
 * Daher nur einmal aufrufen und den Zeiger behalten. NULL ohne Spielersegment (NO_SEGMENT) und bei Fehler. */
const PlayerData *attachPlayerSegment(GameData *game);

void signalHandler(int signal);

#define DEBUG_LOG(...) do { \
    time_t jetzt = time(NULL); \
    struct tm *zeit = localtime(&jetzt); \
    char zeitstempel[sizeof "HH:MM:SS"] = "--:--:--"; \
    if (zeit != NULL) \
        strftime(zeitstempel, sizeof zeitstempel, "%H:%M:%S", zeit); \
    fprintf(stderr, "[DEBUG %s] ", zeitstempel); \
    fprintf(stderr, __VA_ARGS__); \
    fprintf(stderr, "\n"); \
} while (0)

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
* Die Zuordnung im Client wurde mit Mock-Tests
* und am echten Server geprüft.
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

#endif

/* cleanUp.c */
#ifndef CLEANUP_H
#define CLEANUP_H

#include <sys/types.h>
#include <stddef.h>

// Shared Memory vom lokalen Adressraum trennen
int detachSharedMemory(void **address);

// SHM-Segment zur Entfernung markieren
int removeSharedMemory(int *shmid);

// Socket oder Pipe schließen
int closeDescriptor(int *fd);

// Kompatibilität mit bisherigen Aufrufen
int closeFileDescriptor(int *fd);

// Terminierungsstatus des Connectors abholen
int waitForConnector(pid_t pid, int *status); 

// Signalbehandlung
int installCleanupSignals(void);

// Überprüfung der Programmbeendigung
int cleanupRequested(void); 

// Verbleibende Shared-Memory-Segmente entfernen
int removeRemainingSegments(int *ids[], size_t count);

#endif

/* rules.c */
#ifndef RULES_H
#define RULES_H

#include <stdbool.h>

// Spielsteine definieren
#define BLACK 'B'
#define WHITE 'W'
#define EMPTY '*'

#define DIRECTION_COUNT 8

// Acht mögliche Richtungen, die Spieler sich im Spielfeld bewegen kann: Kartesische Richtungsvektoren (dx, dy)
extern const int directions[DIRECTION_COUNT][2];

// Spielfeldgrenzen überprüfen
bool isInsideBoard(
    int rows,
    int cols,
    int row,
    int col);

// Gegenerische Farbe bestimmen
char getOpponent(char player);

// Anzahl umdrehbarer Speilsteine bestimmen
int countFlips(
    int rows,
    int cols,
    char board[rows][cols],
    int row,
    int col,
    int dx,
    int dy,
    char player);

// Spielzug auf Gültigkeit überprüfen
bool isValidMove(
    int rows,
    int cols,
    char board[rows][cols],
    int row,
    int col,
    char player);

#endif

/* flips.c */
#ifndef FLIPS_H
#define FLIPS_H

#include "rules.h"

// Spielzug durchführen und Spielsteine umdrehen
bool applyMove(int rows, int cols, char board[rows][cols], int row, int col, char player);

#endif

