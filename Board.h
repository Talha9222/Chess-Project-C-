#pragma once
#include "Utility.h"
class Player;
class Piece;
class Board
{
	Piece* Ps[8][8];
	Piece* SP;
	int sr, sc, er, ec;
	COLOR Turn;
	Player* players[2];
public:
	Board();
	void Play();
	void move(int, int, int er, int ec);
	void BoardPrint();
	void PlayerMsg();
	void SelectSource();
	void SelectDest();
	bool isValidSource();
	bool isValidDest();
	void UpdateBoard();
	void TurnChange();
	Piece* getaPs(int r, int c);
	const Piece* getaPs(int r, int c) const;
};

