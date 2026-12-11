#include "sysprakClient.h"

#include <stdio.h>
#include <assert.h>
#include <string.h>

// 1. Alle acht möglichen Richtungsvektoren
const int directions[8][2] = {
   {0, 1},              // Nord
   {1, 1},             // Nordwest
   {-1, 1},           // Nordost
 
   {-1, 0},          // West
   {1, 0},          // Ost
   
   {0, -1},         // Süd
   {1, -1},       // Südost
   {-1, -1},     // Südwest
};

// 1. Überprüfen, ob eine Koordinate im Spielfeld liegt
bool isInsideBoard(int rows, int cols, int row, int col) {
    return row >= 0 && row < rows && col >= 0 && col < cols;
}

// 3. Gegnerische Farbe bestimmen
char getOpponent(char player) {
    if (player == BLACK) {
        return WHITE;
    } else {
        return BLACK;
    }

    return '\0';
}

// 4. Anzahl umdrehbarer Spielsteinen bestimmen
int countFlips( int rows, int cols, char board[rows][cols], int row, int col, int dx, int dy, char player) {
    char opponent = getOpponent(player);

    // ungültige Spielerfarbe
    if (opponent == '\0') {
        return 0;
    }

    // Koordinate außerhalb des Spielfeldes 
    if (!isInsideBoard(rows, cols, row, col)) {
        return 0;
    }

    // Zielfeld muss leer sein
    if (board[row][col] != EMPTY) {
        return 0;
    }

    // Ungültige Richtungsvektoren ausschließen
    if(dx < -1 || dx > 1 || dy < -1 || dy > 1 || (dx == 0 && dy == 0)) {
        return 0;
    }

//Transformation vom kartesischen Koordinatensystem zum C-Array
int r = row - dy;
int c = col + dx;

int count = 0;

// Aufeinanderfolgende gegnerische Spielsteine zählen
while (isInsideBoard(rows, cols, r, c) && board[r][c] == opponent) {
    count++;

    r -= dy;
    c += dx;
}

// Reihe muss dann durch eigenen Stein abgeschlossen sein
if (count > 0 && isInsideBoard(rows, cols, r, c) && board[r][c] == player) {
    return count;
}

return 0;
}

// 5. Spielzug auf Gültigkeit überprüfen
bool isValidMove(int rows, int cols, char board[rows][cols], int row, int col, char player) {
    if (!isInsideBoard(rows, cols, row, col)) {
        return false;
    }

    if (board[row][col] != EMPTY) {
        return false;
    }

    // Alle 8 Richtungen überprüfen
    for (int i = 0; i < DIRECTION_COUNT; i++) {
        int dx = directions[i][0];
        int dy = directions[i][1];

        if (countFlips (rows, cols, board, row, col, dx, dy, player) > 0) {
            return true;
        }
    }

    return false;
}
