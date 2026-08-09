#include <windows.h>
#include "Editor.h"

void SetConsoleSettings() {
    // Enable ANSI escape codes
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(hOut, &mode);
    SetConsoleMode(hOut, mode | 0x0004);

    // Set console title and size
    SetConsoleTitle("Paradox v1");
    COORD bufferSize = {80, 25};
    SetConsoleScreenBufferSize(hOut, bufferSize);
    SMALL_RECT windowSize = {0, 0, 79, 24};
    SetConsoleWindowInfo(hOut, TRUE, &windowSize);
}

int main(int argc, char* argv[]) {
    SetConsoleSettings();

    Editor editor;
    editor.run((argc > 1) ? argv[1] : nullptr);
    return 0;
}
