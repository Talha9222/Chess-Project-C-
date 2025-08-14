#include "Utility.h"

// Store original console mode
static DWORD g_prevInputMode = 0;

void EnableConsoleMouseInput() {
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    GetConsoleMode(hIn, &g_prevInputMode);

    // Step 1: required quirk to allow toggling Quick Edit
    SetConsoleMode(hIn, ENABLE_EXTENDED_FLAGS);

    // Step 2: enable mouse + processed input, disable Quick Edit
#ifdef ENABLE_QUICK_EDIT_MODE
    DWORD mode = ENABLE_EXTENDED_FLAGS | ENABLE_MOUSE_INPUT | ENABLE_PROCESSED_INPUT;
    mode &= ~ENABLE_QUICK_EDIT_MODE;   // turn off Quick Edit
#else
    DWORD mode = ENABLE_EXTENDED_FLAGS | ENABLE_MOUSE_INPUT | ENABLE_PROCESSED_INPUT;
#endif
    SetConsoleMode(hIn, mode);

    // Clear any pre-queued input so an old click doesn't trigger immediately
    FlushConsoleInputBuffer(hIn);
}

void RestoreConsoleInputMode() {
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    if (g_prevInputMode) SetConsoleMode(hIn, g_prevInputMode);
}

void getRowColbyLeftClick(int& rpos, int& cpos) {
    HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
    DWORD Events;
    INPUT_RECORD InputRecord;

    // (We already set modes in EnableConsoleMouseInput; leaving here is harmless.)
    SetConsoleMode(hInput, ENABLE_EXTENDED_FLAGS);
#ifdef ENABLE_QUICK_EDIT_MODE
    DWORD mode = ENABLE_EXTENDED_FLAGS | ENABLE_MOUSE_INPUT | ENABLE_PROCESSED_INPUT;
    mode &= ~ENABLE_QUICK_EDIT_MODE;
#else
    DWORD mode = ENABLE_EXTENDED_FLAGS | ENABLE_MOUSE_INPUT | ENABLE_PROCESSED_INPUT;
#endif
    SetConsoleMode(hInput, mode);

    for (;;) {
        ReadConsoleInput(hInput, &InputRecord, 1, &Events);
        if (InputRecord.EventType == MOUSE_EVENT &&
            InputRecord.Event.MouseEvent.dwEventFlags == 0 &&
            (InputRecord.Event.MouseEvent.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED)) {
            cpos = InputRecord.Event.MouseEvent.dwMousePosition.X;
            rpos = InputRecord.Event.MouseEvent.dwMousePosition.Y;
            return;
        }
        // ignore other events (KEY_EVENT, WINDOW_BUFFER_SIZE_EVENT, etc.)
    }
}

void gotoRowCol(int rpos, int cpos)
{
    COORD scrn;
    HANDLE hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    scrn.X = cpos;
    scrn.Y = rpos;
    SetConsoleCursorPosition(hOutput, scrn);
}

void SetClr(int clr)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), clr);
}
