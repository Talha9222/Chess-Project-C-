#include "Board.h"
#include "Rook.h"
#include "Pawn.h"
#include "Knight.h"
#include "Bishop.h"
#include "King.h"
#include "Queen.h"
#include "Player.h"
#include <iostream>
#include<string>

using namespace std;

// ------- helpers for bounds, click mapping, and status line -------
namespace {
    inline bool inBounds(int r, int c) { return r >= 0 && r < 8 && c >= 0 && c < 8; }

    // If you later pretty-print cells wider/taller, adjust these:
    constexpr int BOARD_ORIGIN_ROW = 0;   // where you printed row 0
    constexpr int BOARD_ORIGIN_COL = 0;   // where you printed col 0
    constexpr int CELL_H = 1;             // each square is 1 console row tall
    constexpr int CELL_W = 1;             // each square is 1 character wide

    // Map a raw console click (r,c) to a board cell (br,bc). Returns false if outside.
    bool clickToCell(int r, int c, int& br, int& bc) {
        br = (r - BOARD_ORIGIN_ROW) / CELL_H;
        bc = (c - BOARD_ORIGIN_COL) / CELL_W;
        return inBounds(br, bc);
    }

    // Status line just under the 8x8 board
    constexpr int STATUS_ROW = 9;       // board rows are 0..7 → status at row 9
    constexpr int STATUS_COL = 0;
    constexpr int STATUS_WIDTH = 70;

    inline void ClearStatus() {
        gotoRowCol(STATUS_ROW, STATUS_COL);
        cout << string(STATUS_WIDTH, ' ');
        gotoRowCol(STATUS_ROW, STATUS_COL);
    }
    inline void ShowStatus(const string& msg) {
        ClearStatus();
        cout << msg << flush;
    }
}

Board::Board()
{
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            if (r == 1)            Ps[r][c] = new Pawn(this, r, c, BLACK);
            else if (r == 6)         Ps[r][c] = new Pawn(this, r, c, WHITE);
            else if (r == 0) {
                if (c == 0 || c == 7) Ps[r][c] = new Rook(this, r, c, BLACK);
                else if (c == 1 || c == 6) Ps[r][c] = new Knight(this, r, c, BLACK);
                else if (c == 2 || c == 5) Ps[r][c] = new Bishop(this, r, c, BLACK);
                else if (c == 4)           Ps[r][c] = new King(this, r, c, BLACK);
                else if (c == 3)           Ps[r][c] = new Queen(this, r, c, BLACK);
            }
            else if (r == 7) {
                if (c == 0 || c == 7) Ps[r][c] = new Rook(this, r, c, WHITE);
                else if (c == 1 || c == 6) Ps[r][c] = new Knight(this, r, c, WHITE);
                else if (c == 2 || c == 5) Ps[r][c] = new Bishop(this, r, c, WHITE);
                else if (c == 4)           Ps[r][c] = new King(this, r, c, WHITE);
                else if (c == 3)           Ps[r][c] = new Queen(this, r, c, WHITE);
            }
            else {
                Ps[r][c] = nullptr;
            }
        }
    }

    SP = nullptr;
    sr = sc = er = ec = 0;

    Turn = WHITE;

    string s;
    cout << "Enter BLACK's Player name:";  cin >> s;
    players[0] = new Player(s, BLACK);

    string s1;
    cout << "Enter WHITE's Player name:";  cin >> s1;
    players[1] = new Player(s1, WHITE);
}

void Board::Play()
{
    BoardPrint();

    while (true)
    {
        PlayerMsg();

       
        do
        {
            do {
                SelectSource();
                if (!isValidSource())
                    ShowStatus(players[Turn]->getName() + "'s Turn:  Invalid Selection...");
            } while (!isValidSource());


            do {
                SelectDest();
                if (!isValidDest())
                    ShowStatus(players[Turn]->getName() + "'s Turn:  Invalid Destination...");
            } while (!isValidDest());
            if (!Ps[sr][sc]->isLegal(er, ec)) {
                ShowStatus(players[Turn]->getName() + "'s Turn:  Illegal move...");
            }
        } while (Ps[sr][sc]->isLegal(er, ec) == false);

        UpdateBoard();
        TurnChange();
    }
}

void Board::move(int sr, int sc, int er, int ec)
{
    Ps[er][ec] = Ps[sr][sc];
    Ps[sr][sc] = nullptr;
}

void Board::BoardPrint()
{
    system("cls");
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            if (Ps[r][c] == nullptr) cout << "-";
            else                     Ps[r][c]->print();
        }
        cout << '\n';
    }
    ClearStatus(); // clear any previous messages when redrawing
}

void Board::PlayerMsg()
{
    ShowStatus(players[Turn]->getName() + "'s Turn:");
}

void Board::SelectSource()
{
    // keep reading raw clicks until one falls on the 8x8 board
    int cr, cc;
    do {
        getRowColbyLeftClick(cr, cc);
    } while (!clickToCell(cr, cc, sr, sc));
}

void Board::SelectDest()
{
    int cr, cc;
    do {
        getRowColbyLeftClick(cr, cc);
    } while (!clickToCell(cr, cc, er, ec));
}

bool Board::isValidSource()
{
    if (!inBounds(sr, sc))      return false;
    if (Ps[sr][sc] == nullptr)  return false; // empty square
    return Ps[sr][sc]->getClr() == players[Turn]->getclr();
}

bool Board::isValidDest()
{
    if (!inBounds(er, ec))      return false;
    if (sr == er && sc == ec)   return false; // same square
    if (Ps[er][ec] == nullptr)  return true;  // empty is fine
    return Ps[er][ec]->getClr() != players[Turn]->getclr(); // capture only opponent
}

void Board::UpdateBoard()
{
    // Move updates board array + piece coords
    Ps[sr][sc]->Move(er, ec);

    // Minimal redraw of just the two cells
    gotoRowCol(sr, sc); cout << "-";
    gotoRowCol(er, ec); Ps[er][ec]->print();

    // Park cursor and clear any old error
    ClearStatus();
}

void Board::TurnChange()
{
    Turn = (Turn == BLACK) ? WHITE : BLACK;
}

Piece* Board::getaPs(int r, int c)
{
    return Ps[r][c];
}

const Piece* Board::getaPs(int r, int c) const { return Ps[r][c]; }
