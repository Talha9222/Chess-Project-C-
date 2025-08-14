#include "Pawn.h"
#include "Board.h"
#include <cstdlib>

Pawn::Pawn(Board* _b, int r, int c, COLOR _clr) : Piece(_b, r, c, _clr) {}

void Pawn::print() { cout << (clr == WHITE ? "P" : "p"); }

bool Pawn::isLegal(int er, int ec)
{
    int dir = (clr == WHITE) ? -1 : +1;         // WHITE up, BLACK down
    int startRow = (clr == WHITE) ? 6 : 1;

    int dr = er - ri;
    int dc = ec - ci;

    Piece* dest = b->getaPs(er, ec);

    // 1) Forward one: must be empty and same file
    if (dc == 0 && dr == dir && dest == nullptr) return true;

    // 2) Forward two from start row: both empty
    if (dc == 0 && dr == 2 * dir && ri == startRow) {
        int midr = ri + dir;
        if (b->getaPs(midr, ci) == nullptr && dest == nullptr) return true;
    }

    // 3) Diagonal capture: one step forward, ±1 file, must capture opponent piece
    if (std::abs(dc) == 1 && dr == dir && dest && dest->getClr() != clr) return true;

    return false;
}
