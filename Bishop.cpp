#include "Bishop.h"
#include "Board.h"

Bishop::Bishop(Board* _b, int r, int c, COLOR _clr) : Piece(_b, r, c, _clr) {}

void Bishop::print() { cout << (clr == WHITE ? "B" : "b"); }

bool Bishop::isLegal(int er, int ec)
{
    Piece* dest = b->getaPs(er, ec);
    if (dest && dest->getClr() == clr) return false;

    if (isDiagonal(b, ri, ci, er, ec) && isDiagonalPathClear(b, ri, ci, er, ec)) return true;

    return false;
}
