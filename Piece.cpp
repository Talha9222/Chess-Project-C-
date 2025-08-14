#include "Piece.h"
#include "Board.h"

Piece::Piece(Board* _b, int r, int c, COLOR _clr)
    : b(_b), ri(r), ci(c), clr(_clr) {}

COLOR Piece::getClr() {
    return clr;
}

void Piece::Move(int er, int ec) {
    b->move(ri, ci, er, ec);  // update board array
    ri = er;
    ci = ec;
}

bool Piece::isHorizontal(Board* b, int sr, int sc, int er, int ec) {
    return sr == er && sc != ec;
}

bool Piece::isVertical(Board* b, int sr, int sc, int er, int ec) {
    return sc == ec && sr != er;
}

bool Piece::isDiagonal(Board* b, int sr, int sc, int er, int ec) {
    return abs(er - sr) == abs(ec - sc) && sr != er;
}

bool Piece::isHorizontalPathClear(Board* b, int sr, int sc, int er, int ec) {
    if (sr != er) return false;
    int step = (ec > sc) ? 1 : -1;
    for (int c = sc + step; c != ec; c += step) {
        if (b->getaPs(sr, c) != nullptr) return false;
    }
    return true;
}

bool Piece::isVerticalPathClear(Board* b, int sr, int sc, int er, int ec) {
    if (sc != ec) return false;
    int step = (er > sr) ? 1 : -1;
    for (int r = sr + step; r != er; r += step) {
        if (b->getaPs(r, sc) != nullptr) return false;
    }
    return true;
}

bool Piece::isDiagonalPathClear(Board* b, int sr, int sc, int er, int ec) {
    int dr = er - sr, dc = ec - sc;
    if (abs(dr) != abs(dc) || dr == 0) return false;
    int stepr = (dr > 0) ? 1 : -1;
    int stepc = (dc > 0) ? 1 : -1;
    int r = sr + stepr, c = sc + stepc;
    while (r != er && c != ec) {
        if (b->getaPs(r, c) != nullptr) return false;
        r += stepr; c += stepc;
    }
    return true;
}
