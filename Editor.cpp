#include <iomanip>
#include <cstring>
#include <conio.h>
#include <windows.h>
#include "Editor.h"

// Terminal control commands // ansi smth

const char* CLR_SCR = "\033[2J\033[H";    // Clear entire screen and go to top-left
const char* CLR_EOL = "\033[K";            // Clear from cursor to end of line
const char* CLR_COL = "\033[36m";          // Set text color to cyan (for line numbers)
const char* CLR_INV = "\033[7m";           // Set inverted colors (white background)
const char* CLR_RST = "\033[0m";           // Reset all colors back to normal

void Editor::clearScreen() {
    cout << CLR_SCR;
}

void Editor::moveCursor(int row, int col) {
    cout << "\033[" << (row + 1) << ";" << (col + 1) << "H";
}

int Editor::readKey() {
    int ch = getch();
    if (ch == 0 || ch == 224) {
        ch = getch();
        if (ch == 72) return KEY_UP;
        if (ch == 80) return KEY_DOWN;
        if (ch == 75) return KEY_LEFT;
        if (ch == 77) return KEY_RIGHT;
        if (ch == 83) return KEY_DELETE;
        return ch;
    }
    return ch;
}

void Editor::clampCursor() {
    int total = doc.getTotalLines();
    if (total <= 0) { cursorLine = 0; cursorCol = 0; return; }
    if (cursorLine < 0) cursorLine = 0;
    if (cursorLine >= total) cursorLine = total - 1;
    Line* line = doc.getLine(cursorLine);
    int lineLen = line ? line->getLength() : 0;
    if (cursorCol < 0) cursorCol = 0;
    if (cursorCol > lineLen) cursorCol = lineLen;
}

void Editor::clearSelection() {
    hasSelection = false;
    selStartLine = 0; selStartCol = 0;
    selEndLine = 0; selEndCol = 0;
}

void Editor::getSelectionBounds(int& r1, int& c1, int& r2, int& c2) {
    if (selStartLine < selEndLine || (selStartLine == selEndLine && selStartCol <= selEndCol)) {
        r1 = selStartLine; c1 = selStartCol;
        r2 = selEndLine;   c2 = selEndCol;
    } else {
        r1 = selEndLine;   c1 = selEndCol;
        r2 = selStartLine; c2 = selStartCol;
    }
}

void Editor::selectAll() {
    hasSelection = true;
    selStartLine = 0; selStartCol = 0;
    int total = doc.getTotalLines();
    if (total <= 0) { selEndLine = 0; selEndCol = 0; return; }
    selEndLine = total - 1;
    Line* lastLine = doc.getLine(selEndLine);
    selEndCol = lastLine ? lastLine->getLength() : 0;
}

void Editor::copySelection() {
    if (!hasSelection) return;

    int r1, c1, r2, c2;
    getSelectionBounds(r1, c1, r2, c2);

    clipboard.clear();
    for (int line = r1; line <= r2; line++) {
        Line* l = doc.getLine(line);
        if (!l) continue;
        int from = (line == r1) ? c1 : 0;
        int to = (line == r2) ? c2 : l->getLength();
        for (int c = from; c < to; c++) {
            clipboard.append(l->getCharAt(c));
        }
        if (line < r2) clipboard.append('\n');
    }
}

void Editor::pasteClipboard() {
    if (clipboard.getLength() == 0) return;

    for (int i = 0; i < clipboard.getLength(); i++) {
        char ch = clipboard.getCharAt(i);
        if (ch == '\n' || ch == '\r') {
            doc.splitLineAt(cursorLine, cursorCol);
            cursorLine++;
            cursorCol = 0;
        } else {
            Line* line = doc.getLine(cursorLine);
            if (line) {
                line->insertChar(cursorCol, ch);
                cursorCol++;
            }
        }
    }
    clearSelection();
}

void Editor::cutSelection() {
    if (!hasSelection) return;
    copySelection();

    int r1, c1, r2, c2;
    getSelectionBounds(r1, c1, r2, c2);

    if (r1 == r2) {
        Line* line = doc.getLine(r1);
        if (line) {
            for (int c = c2 - 1; c >= c1; c--) line->deleteChar(c);
        }
    } else {
        Line* firstLine = doc.getLine(r1);
        if (firstLine) {
            int len = firstLine->getLength();
            for (int c = len - 1; c >= c1; c--) firstLine->deleteChar(c);
        }
        Line* lastLine = doc.getLine(r2);
        if (lastLine) {
            for (int c = c2 - 1; c >= 0; c--) lastLine->deleteChar(c);
        }
        for (int i = r2; i > r1; i--) {
            doc.joinLineWithPrevious(i);
        }
    }

    cursorLine = r1;
    cursorCol = c1;
    clearSelection();
    clampCursor();
}

void Editor::render() {
    clearScreen();
    int total = doc.getTotalLines();
    if (total < 1) total = 1;

    int selR1, selC1, selR2, selC2;
    if (hasSelection) getSelectionBounds(selR1, selC1, selR2, selC2);

    for (int row = 0; row < visibleRows; row++) {
        moveCursor(row, 0);
        if (row < total) {
            if (showLineNumbers) {
                cout << CLR_COL << setw(3) << row + 1 << "| " << CLR_RST;
            }

            Line* line = doc.getLine(row);
            if (line) {
                if (hasSelection && row >= selR1 && row <= selR2) {
                    int from = (row == selR1) ? selC1 : 0;
                    int to = (row == selR2) ? selC2 : line->getLength();
                    int len = line->getLength();

                    for (int c = 0; c < len; c++) {
                        if (c >= from && c < to) cout << CLR_INV;
                        cout << line->getCharAt(c);
                        if (c >= from && c < to) cout << CLR_RST;
                    }
                } else {
                    cout << line->getContent();
                }
            }
        }
        cout << CLR_EOL;
    }

    moveCursor(visibleRows + 1, 0);
    cout << CLR_INV << " PARADOX v1 " << CLR_RST;
    cout << " Ln " << cursorLine + 1 << "/" << total
         << "  Col " << cursorCol + 1 << "  " << left << setw(20) << doc.getFilename();

    moveCursor(visibleRows + 2, 0);
    if (inCommand) {
        cout << ":" << commandBuffer << "  (Enter to run, Esc to cancel)";
    } else if (hasSelection) {
        cout << CLR_INV << " SEL " << CLR_RST << " Ctrl+C:copy  Ctrl+X:cut  Ctrl+V:paste  Ctrl+A:all";
    } else {
        cout << " :cmd  arrows:move  del/backspace  enter  tab  Ctrl+A/C/V/X";
    }

    int screenRow = cursorLine;
    if (screenRow < 0) screenRow = 0;
    if (screenRow >= visibleRows) screenRow = visibleRows - 1;
    moveCursor(screenRow, cursorCol + (showLineNumbers ? 5 : 0));
    cout << flush;
}

void Editor::handleKey(int key) {
    if (key == KEY_CTRL_A) { selectAll(); return; }
    if (key == KEY_CTRL_C) { copySelection(); return; }
    if (key == KEY_CTRL_V) { pasteClipboard(); return; }
    if (key == KEY_CTRL_X) { cutSelection(); return; }

    if (key == KEY_LEFT) { if (cursorCol > 0) cursorCol--; clampCursor(); clearSelection(); return; }
    if (key == KEY_RIGHT) { Line* line = doc.getLine(cursorLine); if (line && cursorCol < line->getLength()) cursorCol++; clampCursor(); clearSelection(); return; }
    if (key == KEY_UP) { if (cursorLine > 0) cursorLine--; clampCursor(); clearSelection(); return; }
    if (key == KEY_DOWN) { if (cursorLine < doc.getTotalLines() - 1) cursorLine++; clampCursor(); clearSelection(); return; }

    if (key == ':') { inCommand = true; commandBuffer.clear(); return; }

    Line* line = doc.getLine(cursorLine);
    if (!line) return;

    if (key == KEY_ENTER) {
        doc.splitLineAt(cursorLine, cursorCol);
        cursorLine++;
        cursorCol = 0;
        clearSelection();
        return;
    }
    if (key == KEY_BACKSPACE) {
        if (cursorCol > 0) {
            line->deleteChar(cursorCol - 1);
            cursorCol--;
        } else {
            int joinCol = doc.joinLineWithPrevious(cursorLine);
            if (joinCol >= 0) { cursorLine--; cursorCol = joinCol; }
        }
        clearSelection();
        return;
    }
    if (key == KEY_DELETE) {
        if (cursorCol < line->getLength()) line->deleteChar(cursorCol);
        clearSelection();
        return;
    }
    if (key == KEY_TAB) {
        for (int i = 0; i < 4; i++) { line->insertChar(cursorCol, ' '); cursorCol++; }
        clearSelection();
        return;
    }
    if (key >= 32 && key <= 126) {
        line->insertChar(cursorCol, (char)key);
        cursorCol++;
        clearSelection();
    }
}

void Editor::handleCommand(int key) {
    if (key == KEY_ENTER) { inCommand = false; executeCommand(commandBuffer.toCString()); return; }
    if (key == KEY_BACKSPACE) {
        if (commandBuffer.getLength() > 0)
            commandBuffer.removeAt(commandBuffer.getLength() - 1);
        else
            inCommand = false;
        return;
    }
    if (key >= 32 && key <= 126) commandBuffer.append((char)key);
}

void Editor::executeCommand(const char* cmd) {
    if (strcmp(cmd, "w") == 0) {
        doc.saveBinary(doc.getFilename().toCString());
    } else if (strcmp(cmd, "q") == 0) {
        running = false;
    } else if (strcmp(cmd, "wq") == 0) {
        doc.saveBinary(doc.getFilename().toCString());
        running = false;
    } else if (strcmp(cmd, "q!") == 0) {
        running = false;
    } else if (strcmp(cmd, "set number") == 0) {
        showLineNumbers = true;
    } else if (strcmp(cmd, "set nonumber") == 0) {
        showLineNumbers = false;
    }
}

Editor::Editor() {
    inCommand = false;
    cursorLine = 0; cursorCol = 0;
    visibleRows = 20;
    showLineNumbers = true;
    running = false;
    hasSelection = false;
    selStartLine = 0; selStartCol = 0;
    selEndLine = 0; selEndCol = 0;
}

void Editor::run(const char* startFile) {
    clearScreen();

    if (startFile && doc.loadBinary(startFile))
        doc.setFilename(startFile);

    running = true;
    clampCursor();
    while (running) {
        render();
        int key = readKey();
        if (inCommand) handleCommand(key);
        else handleKey(key);
    }

    clearScreen();
    cout << "Paradox v1 closed." << endl;
}
