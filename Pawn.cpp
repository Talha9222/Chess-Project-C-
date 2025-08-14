#include "Pawn.h"

Pawn::Pawn(Board* _b, int r, int c, COLOR _clr):Piece(_b,r,c,_clr)
{

}

void Pawn::print()
{
	if (clr == WHITE)
	{
		cout << "P";
	}
	else
	{
		cout << "p";
	}
}

bool Pawn::isLegal(int er, int ec)
{
	return false;
}
