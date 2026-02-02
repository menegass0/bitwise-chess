#ifndef STATE_H
#define STATE_H

#include "piece.h"

typedef struct {
    PieceList *list;
    int turn;
    __uint8_t selected;
    uint64_t possible_moves;
} AppState;

AppState *regenerateTable(void);
void calcMoves(AppState * state, Piece * piece);
// void freeState(AppState *state);


#endif