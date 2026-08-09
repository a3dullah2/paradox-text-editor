#include "Paragraph.h"

Paragraph::Paragraph() {
    lines.push_back(Line());
}

int Paragraph::getLineCount() const { return (int)lines.size(); }
Line& Paragraph::getLine(int i) { return lines[i]; }

void Paragraph::insertLine(int i, const Line& newLine) {
    if (i < 0) i = 0;
    if (i > (int)lines.size()) i = (int)lines.size();
    lines.insert(lines.begin() + i, newLine);
}

void Paragraph::removeLine(int i) {
    if (i >= 0 && i < (int)lines.size())
        lines.erase(lines.begin() + i);
}

void Paragraph::write(ofstream& out) const {
    int count = (int)lines.size();
    out.write((char*)&count, sizeof(int));
    for (int i = 0; i < count; i++) lines[i].write(out);
}

void Paragraph::read(ifstream& in) {
    int count;
    in.read((char*)&count, sizeof(int));
    lines.clear();
    lines.resize(count);
    for (int i = 0; i < count; i++) lines[i].read(in);
}
