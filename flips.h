#ifndef FLIPS_H
#define FLIPS_H

#include "rules.h"

// Spielzug durchführen und Spielsteine umdrehen
bool applyMove(int rows, int cols, char board[rows][cols], int row, int col, char player);

#endif