#include "rules.h"
#include "flips.h"

#include <stdio.h>
#include <assert.h>
#include <string.h>

int main(void) {
    char board [8][8];

    // Alle Spielfelder initialisieren
    memset (board, EMPTY, sizeof board);

    // Startposition
    board[3][3] = WHITE;
    board[3][4] = BLACK;

    board[4][3] = BLACK;
    board[4][4] = WHITE;

    // Test 1: Außerhalb des Spielfeldes
    assert(!isValidMove(8, 8, board, -1, 0, BLACK));

    // Test 2: Feld bereits besetzt
    assert(!isValidMove(8, 8, board, 3, 3, BLACK));

    // Test 3: Kein gegenerischer Nachbarstein
    assert(!isValidMove(8, 8, board, 0, 0, BLACK));

    //Test 4: Gültiger Spielzug D3
    assert(isValidMove(8, 8, board, 2, 3, BLACK));

    // Test 5: Spielzug durchführen
    assert(applyMove(8, 8, board, 2, 3, BLACK));

    // Test 6: Spielsteine kontrollieren
    assert(board[2][3] == BLACK);
    assert(board[3][3] == BLACK);

    // Test 7: Alle 8 Richtungen
    memset(board, EMPTY, sizeof board);

    for (int i = 0; i < 8; i++) {
        int dx = directions[i][0];
        int dy = directions[i][1];
        
        board[3 - dy][3 + dx] = WHITE;

        board[3 - 2 * dy][3 + 2 * dx] = BLACK;


    }

    assert(applyMove(8, 8, board, 3, 3, BLACK));

    for (int i = 0; i < 8; i++) {
        assert(board[3 + directions[i][0]] [3 + directions[i][1]] == BLACK);
    }

    // Test 8: Ungültiger Spielzug verändert nichts
    char copy[8][8];

    memcpy(copy, board, sizeof board);

    assert(!applyMove(8, 8, board, 3, 3, WHITE));

    assert(memcmp(copy, board, sizeof board) == 0);

    printf("Regelwerk und Umdrehen: Alle Tests sind erfolgreich bestanden!\n");

    return 0;
}