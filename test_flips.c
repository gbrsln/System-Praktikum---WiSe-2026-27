#include "rules.h"
#include "flips.h"

#include <stdio.h>
#include <assert.h>
#include <string.h>

int main (void) {
    char board[8][8];

    // Test 1: Spielfeld initialisieren
    memset(board, EMPTY, sizeof board);

    board[3][3] = WHITE;
    board[3][4] = BLACK;

    board[4][3] = BLACK;
    board[4][4] = WHITE;

    printf("Test 1: Initialisierung erfolgreich.\n");

    // Test 2: Gültigen Spielzug D3 durchführen^
    printf("isValidMove: %d\n", isValidMove(8, 8, board, 2, 3, BLACK));

    printf("countFlips: %d\n", countFlips(8, 8, board, 2, 3, 0, -1, BLACK));

    fflush(stdout);

    assert(applyMove(8, 8, board, 2, 3, BLACK));

    assert(board[2][3] == BLACK);
    assert(board[3][3] == BLACK);

    printf("Test 2: Umdrehen erfolgreich.\n");

    // Test 3: Ungültigen Spielzug verhindern
    char copy[8][8];

    memcpy(copy, board, sizeof board);

    assert(!applyMove(8, 8, board, 0, 0, BLACK));
    assert(memcmp(copy, board, sizeof board) == 0);

    printf("Test 3: Ungültiger Zug verhindert.\n");

    // Test 4: Alle 8 Richtungen testen
    memset(board, EMPTY, sizeof board);

    for (int i = 0; i < 8; i++) {
        int dx = directions[i][0];
        int dy = directions[i][1];

        board[3 - dy][3 + dx] = WHITE;
        board[3 - 2 * dy][3 + 2 * dx] = BLACK;
    }

    assert(applyMove(8, 8, board, 3, 3, BLACK));
    assert(board[3][3] == BLACK);

    for (int i = 0; i < 8; i++) {
        int dx = directions[i][0];
        int dy = directions[i][1];

        assert(board[3 - dy][3 + dx] == BLACK);
    }

    printf("Test 4: Alle acht Richtungen erfolgreich.\n");

    // Test 5: Mehrere gegenerische Spielsteine umdrehen
    memset(board, EMPTY, sizeof board);

    board[3][1] = WHITE;
    board[3][2] = WHITE;
    board[3][3] = WHITE;
    board[3][4] = BLACK;

    assert(applyMove(8, 8, board, 3, 0, BLACK));

    for (int col = 0; col <= 4; col++) {
        assert(board[3][col] == BLACK);
    }

    printf("Test 5: Mehrere Spielsteine umgedreht.\n");

    // Test 6: Weißer Spieler
    memset(board, EMPTY, sizeof board);

    board[3][1] = BLACK;
    board[3][2] = WHITE;
    
    assert(applyMove(8, 8, board, 3, 0, WHITE));

    assert(board[3][0] == WHITE);
    assert(board[3][1] == WHITE);

    printf("Test 6: Weißer Spieler erfolgreich·\n");

    // Test 7: Außerhalb des Spielfeldes
    assert(!applyMove(8, 8, board, -1, 0, BLACK));
    assert(!applyMove(8, 8, board, 8, 0, BLACK));
    assert(!applyMove(8, 8, board, 0, 8, BLACK));

    printf("Test 7: Spielfeldgrenzen korrekt.\n");

    printf("\nAlle Flip-Tests sind erfolgreich bestanden!\n");

    return 0;
}
