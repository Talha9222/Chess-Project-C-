#pragma once
#include <windows.h>
#include <conio.h>
#include <iostream>
using namespace std;

enum COLOR { BLACK, WHITE};

void getRowColbyLeftClick(int& rpos, int& cpos);

void gotoRowCol(int rpos, int cpos);

void SetClr(int clr);
void EnableConsoleMouseInput();
void RestoreConsoleInputMode();