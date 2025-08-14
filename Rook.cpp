#include "Rook.h"
#include "Board.h" 
Rook::Rook(Board* _b, int r, int c, COLOR _clr) :Piece(_b, r, c, _clr)
{

}

void Rook::print()
{
	if (clr == WHITE)
	{
		cout << "R";
	}
	else
	{
		cout << "r";
	}
}

bool Rook::isLegal(int er, int ec)
{
	// Cannot capture own piece
	Piece* dest = b->getaPs(er, ec);
	if (dest && dest->getClr() == clr) return false;

	// Horizontal or vertical with clear path
	if (isHorizontal(b, ri, ci, er, ec) && isHorizontalPathClear(b, ri, ci, er, ec)) return true;
	if (isVertical(b, ri, ci, er, ec) && isVerticalPathClear(b, ri, ci, er, ec)) return true;

	return false;
}

