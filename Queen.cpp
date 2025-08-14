#include "Queen.h"
#include "Board.h"

Queen::Queen(Board* _b, int r, int c, COLOR _clr) : Piece(_b, r, c, _clr) {}

void Queen::print() { cout << (clr == WHITE ? "Q" : "q"); }

bool Queen::isLegal(int er, int ec)
{
    Piece* dest = b->getaPs(er, ec);
    if (dest && dest->getClr() == clr) return false;

    // Rook-like
    if (isHorizontal(b, ri, ci, er, ec) && isHorizontalPathClear(b, ri, ci, er, ec)) return true;
    if (isVertical(b, ri, ci, er, ec) && isVerticalPathClear(b, ri, ci, er, ec)) return true;

    // Bishop-like
    if (isDiagonal(b, ri, ci, er, ec) && isDiagonalPathClear(b, ri, ci, er, ec)) return true;

    return false;
}
