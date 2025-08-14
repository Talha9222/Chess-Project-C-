#pragma once
#include<string>
#include"Utility.h"
using namespace std;
class Player
{
	string name;
	COLOR clr;
public:
	Player(string s, COLOR _clr);
	COLOR getclr();
	string getName();
};

