#include "sysprakClient.h"

bool applyMove(int rows, int cols, char board[rows][cols], int row, int col, char player) {
    // 1. Gültigkeit des Spielers überprüfen
    if (!isValidMove(rows, cols, board, row, col, player)) {
        return false;
    }

    // Dann alle 8 Richtungen untersuchen
    for (int i = 0; i < DIRECTION_COUNT; i++) {
         int dx = directions[i][0];
         int dy = directions[i][1];

         // Anzahl umdrehbarer Spielsteinen bestimmen
         int count = countFlips(rows, cols, board, row, col, dx, dy, player);

         // Gegnerische Spielsteine bestimmen
         for (int j = 1; j <= count; j++) {
            int r = row - j * dy;
            int c = col + j * dx;

            board[r][c] = player;
         }
    }

    // Eigenen Stein auf dem Zielfeld setzen
    board[row][col] = player;
    return true;
}
