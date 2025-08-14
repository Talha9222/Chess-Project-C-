#include "Player.h"

Player::Player(string s, COLOR _clr):name(s),clr(_clr)
{
}

COLOR Player::getclr()
{
	return clr;
}

string Player::getName()
{
	return name;
}
