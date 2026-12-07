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