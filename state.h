#ifndef STATE_H
#define STATE_H

#include "piece.h"

typedef struct {
    PieceList *list;
    int turn;
} AppState;

AppState *regenerateTable(void);
// void freeState(AppState *state);


#endif