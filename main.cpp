#include "Board.h"
#include "Utility.h"   // for EnableConsoleMouseInput / RestoreConsoleInputMode
#include <iostream>
using namespace std;

int main() {
    Board b; // Board constructor will ask names using cin
    EnableConsoleMouseInput();  // only after cin is done
    b.Play();
    RestoreConsoleInputMode();
}

