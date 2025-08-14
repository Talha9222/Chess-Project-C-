#pragma once
#include"Utility.h"
class Board;
class Piece
{
protected:
	static bool isHorizontal(Board* b, int sr,int sc,int er,int ec);
	static bool isVertical(Board* b, int sr, int sc, int er, int ec);
	static bool isDiagonal(Board* b, int sr, int sc, int er, int ec);
	static bool isHorizontalPathClear(Board* b, int sr, int sc, int er, int ec);
	static bool isVerticalPathClear(Board* b, int sr, int sc, int er, int ec);
	static bool isDiagonalPathClear(Board* b, int sr, int sc, int er, int ec);
	int ri, ci;
	COLOR clr;
	Board* b;
public:
	Piece(Board* _b,int r, int c, COLOR _clr);
	virtual void print() = 0;
	virtual bool isLegal(int er, int ec) = 0;
	void Move(int er, int ec);
	COLOR getClr();
};

