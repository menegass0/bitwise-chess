#ifndef PIECE_H
#define PIECE_H

#include <stdint.h>
#include <stddef.h>

typedef struct Piece {
    uint8_t position_color_moved;
    uint8_t type;
    struct Piece *next;
} Piece;

typedef struct {
    Piece *head;
} PieceList;

/* list management */
void initList(PieceList *list);
Piece *createPiece(uint8_t position_color_moved, uint8_t type);
void pushList(PieceList *list, Piece *piece);
// void freeList(PieceList *list);
void printPiecesPositions(PieceList * list);
void printPiece(Piece * p);
void reverseList(PieceList *list);

Piece * getItemAtCoords(PieceList * list, __uint8_t x, __uint8_t y);
Piece * getItemAtPosition(PieceList * list, int position);

#endif