#include "Document.h"

using namespace std;

const int KEY_UP = 1000, KEY_DOWN = 1001, KEY_LEFT = 1002, KEY_RIGHT = 1003;
const int KEY_DELETE = 1008;
const int KEY_ENTER = 13, KEY_BACKSPACE = 8, KEY_TAB = 9;
const int KEY_CTRL_A = 1, KEY_CTRL_C = 3, KEY_CTRL_V = 22, KEY_CTRL_X = 24;

class Editor {
private:
    Document doc;
    bool inCommand;
    int cursorLine, cursorCol;
    int visibleRows;
    bool showLineNumbers;
    bool running;
    MyString commandBuffer;

    bool hasSelection;
    int selStartLine, selStartCol, selEndLine, selEndCol;
    MyString clipboard;

    void clampCursor();
    void moveCursor(int row, int col);
    void clearScreen();
    int readKey();
    void render();
    void handleKey(int key);
    void handleCommand(int key);
    void executeCommand(const char* cmd);

    void copySelection();
    void pasteClipboard();
    void cutSelection();
    void selectAll();
    void clearSelection();
    void getSelectionBounds(int& r1, int& c1, int& r2, int& c2);

public:
    Editor();
    void run(const char* startFile = nullptr);
};
