#include "Knight.h"
#include "Board.h"
#include <cstdlib>

Knight::Knight(Board* _b, int r, int c, COLOR _clr) : Piece(_b, r, c, _clr) {}

void Knight::print() { cout << (clr == WHITE ? "N" : "n"); } // avoid K/k clash with King

bool Knight::isLegal(int er, int ec)
{
    Piece* dest = b->getaPs(er, ec);
    if (dest && dest->getClr() == clr) return false;

    int dr = std::abs(er - ri);
    int dc = std::abs(ec - ci);
    return (dr == 2 && dc == 1) || (dr == 1 && dc == 2);
}
