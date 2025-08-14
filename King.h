#pragma once
#include "Piece.h"
class King :
    public Piece
{
public:
    King(Board* _b, int r, int c, COLOR _clr);
    void print() override;
    bool isLegal(int er, int ec) override;
};

