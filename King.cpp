#include "King.h"
#include "Board.h"
#include <cstdlib>

King::King(Board* _b, int r, int c, COLOR _clr) : Piece(_b, r, c, _clr) {}

void King::print() { cout << (clr == WHITE ? "K" : "k"); }

bool King::isLegal(int er, int ec)
{
    Piece* dest = b->getaPs(er, ec);
    if (dest && dest->getClr() == clr) return false;

    int dr = std::abs(er - ri);
    int dc = std::abs(ec - ci);

    // one square in any direction
    return (dr <= 1 && dc <= 1) && !(dr == 0 && dc == 0);
}
