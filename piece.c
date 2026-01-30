#include "piece.h"
#include <stdio.h>
#include <stdlib.h>

void initList(PieceList *list) {
    list->head = NULL;
}

Piece *createPiece(uint8_t position_color_moved, uint8_t type) {
    Piece *p = malloc(sizeof(Piece));
    if (!p) return NULL;

    p->position_color_moved = position_color_moved;
    p->type = type;
    p->next = NULL;
    return p;
}

void pushList(PieceList *list, Piece *piece) {
    piece->next = list->head;
    list->head = piece;
}

char * returnBinary(int num) {
    static char bin[9]; // 32 bits + null terminator
    int i;

    for (i = 7; i >= 0; i--) {
        bin[7 - i] = ((num >> i) & 1) + '0';
    }
    bin[8] = '\0';
    
    return bin;
}


void printPiecesPositions(PieceList * list){
    for (Piece *p = list->head; p != NULL; p = p->next) {
        printf("%s-%d-%d\n", returnBinary(p->position_color_moved), (p->position_color_moved >> 3) & 0x07, p->position_color_moved & 0x07);
    }
}

// void freeList(PieceList *list) {
//     Piece *p = list->head;
//     while (p) {
//         Piece *next = p->nextpiece;
//         free(p);
//         p = next;
//     }
//     list->head = NULL;
// }