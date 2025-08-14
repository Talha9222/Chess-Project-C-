#include "Piece.h"
#include"Board.h"

bool Piece::isHorizontal(int sr, int sc, int er, int ec)
{
	return sr==er;
}

bool Piece::isVertical(int sr, int sc, int er, int ec)
{
	return sc==ec;
}

bool Piece::isDiagonal(int sr, int sc, int er, int ec)
{
	int dr = abs(sr - er);
	int dc = abs(sc - ec);
	return dr == dc;
}

bool Piece::isHorizontalPathClear(Board* b, int sr, int sc, int er, int ec)
{
	if (sc < ec)
	{
		for (int c = sr+1; c < ec; c++)
		{
			if (b->getaPs(sr, c) != nullptr)
				return false;
			return true;
		}
	}
	else
	{
		for (int c = ec+1; c > sc; c++)
		{
			if (b->getaPs(sr, c) != nullptr)
				return false;
			return true;
		}
	}
}

bool Piece::isVerticalPathClear(Board* b, int sr, int sc, int er, int ec)
{
	if (sc < ec)
	{
		for (int r = sr + 1; r < er; r++)
		{
			if (b->getaPs(r, ec) != nullptr)
				return false;
			return true;
		}
	}
	else
	{
		for (int r = er + 1; r > sr; r++)
		{
			if (b->getaPs(r, ec) != nullptr)
				return false;
			return true;
		}
	}
}

bool Piece::isDiagonalPathClear(Board* b, int sr, int sc, int er, int ec)
{
	return false;
}

Piece::Piece(Board* _b, int r, int c, COLOR _clr)
{
	this->b = _b;
	this->ri = r;
	this->ci = c;
	this->clr = _clr;
}

void Piece::Move(int er, int ec)
{
	b->move(this->ri, this->ci, er, ec);
	this->ri = er;
	this->ci = ec;
}

COLOR Piece::getClr()
{
	return clr;
}
