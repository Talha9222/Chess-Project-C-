#pragma once
#include "Piece.h"
class Pawn :
    public Piece
{
public:
    Pawn(Board* _b, int r, int c, COLOR _clr);
    void print() override;
    bool isLegal(int er, int ec) override;
};

