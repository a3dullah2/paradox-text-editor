#include <vector>
#include "Line.h"
using namespace std;

class Paragraph {
private:
    vector<Line> lines;
public:
    Paragraph();
    int getLineCount() const;
    Line& getLine(int i);
    void insertLine(int i, const Line& newLine);
    void removeLine(int i);
    void write(ofstream& out) const;
    void read(ifstream& in);
};
