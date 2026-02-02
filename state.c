#include "state.h"
#include "piece.h"
#include <stdio.h>
#include <stdlib.h>

static const uint8_t back_rank[8] = {
    1, 2, 3, 4, 5, 3, 2, 1
};

AppState *regenerateTable(void) {
    AppState *state = malloc(sizeof(AppState));
    if (!state) return NULL;

    PieceList *list = malloc(sizeof(PieceList));
    if (!list) {
        free(state);
        return NULL;
    }

    initList(list);

    state->turn = 0;
    state->list = list;

    for (uint8_t i = 0; i < 32; i++) {
        uint8_t pos_color_mv = 0;
        uint8_t type = 0;

        if (i < 16) { // white
            if (i < 8)
                type = back_rank[i & 7];

            pos_color_mv |= (i >> 3) << 3;
            pos_color_mv |= (i & 7);
        } else { // black
            if (i >= 24)
                type = back_rank[i & 7];

            pos_color_mv |= ((i >> 3) + 4) << 3;
            pos_color_mv |= (i & 7);
            pos_color_mv |= (1 << 6);
        }

        Piece *p = createPiece(pos_color_mv, type);
        if (p)
            pushList(list, p);
    }

    reverseList(list);

    return state;
}

void calcMoves(AppState * state, Piece * piece){
    if(piece->type == 0){
        //check if white
        if(((piece->position_color_moved >> 6) & 0x01) == 1){
            state->possible_moves = 0; 
            __uint8_t x = ((piece->position_color_moved >> 3) & 0x07);
            __uint8_t y = (piece->position_color_moved & 0x07);

            state->possible_moves |= 1ULL << (63 - (((x - 1) * 8) + y));

            // check if haven't already moved once
            if(((piece->position_color_moved >> 7) & 0x01) != 1){
                state->possible_moves |= 1ULL << (63 - (((x - 2) * 8) + y));
            }
        }

        for(int i = 63; i >= 0; i--){
            printf("%ld", (state->possible_moves >> i) & 1);
            if(i % 8 == 0){
                printf("\n");
            }
        }
        printf("\n");
    }
}

// void freeState(AppState *state) {
//     if (!state) return;

//     freeList(state->list);
//     free(state->list);
//     free(state);
// }