#pragma once
#include "Piece.h"
class Queen :
    public Piece
{
public:
    Queen(Board* _b, int r, int c, COLOR _clr);
    void print() override;
    bool isLegal(int er, int ec) override;
};

