#include "Document.h"

Document::Document() : filename("untitled") {
    chapters.push_back(Chapters());
}

const MyString& Document::getFilename() const { return filename; }
void Document::setFilename(const char* name) { filename = MyString(name); }

Paragraph& Document::getActive() {
    return chapters[0].getSection(0).getParagraph(0);
}

int Document::getTotalLines() {
    return getActive().getLineCount();
}

Line* Document::getLine(int idx) {
    Paragraph& p = getActive();
    if (idx < 0 || idx >= p.getLineCount()) return nullptr;
    return &p.getLine(idx);
}

void Document::deleteLineAt(int idx) {
    Paragraph& p = getActive();
    if (idx < 0 || idx >= p.getLineCount()) return;
    if (p.getLineCount() > 1)
        p.removeLine(idx);
    else
        p.getLine(idx).setContent("");
}

void Document::insertLineAfter(int idx) {
    Paragraph& p = getActive();
    if (idx < 0) idx = 0;
    if (idx > p.getLineCount()) idx = p.getLineCount();
    p.insertLine(idx + 1, Line());
}

void Document::insertLineBefore(int idx) {
    Paragraph& p = getActive();
    if (idx < 0) idx = 0;
    if (idx > p.getLineCount()) idx = p.getLineCount();
    p.insertLine(idx, Line());
}

void Document::splitLineAt(int idx, int col) {
    Paragraph& p = getActive();
    if (idx < 0 || idx >= p.getLineCount()) return;
    Line& current = p.getLine(idx);
    if (col < 0) col = 0;
    if (col > current.getLength()) col = current.getLength();

    MyString tail;
    for (int k = col; k < current.getLength(); k++)
        tail.append(current.getCharAt(k));
    while (current.getLength() > col)
        current.deleteChar(col);

    Line newLine;
    newLine.setContent(tail.toCString());
    p.insertLine(idx + 1, newLine);
}

int Document::joinLineWithPrevious(int idx) {
    Paragraph& p = getActive();
    if (idx <= 0 || idx >= p.getLineCount()) return -1;
    Line& prev = p.getLine(idx - 1);
    Line& current = p.getLine(idx);
    int joinCol = prev.getLength();
    for (int k = 0; k < current.getLength(); k++)
        prev.appendChar(current.getCharAt(k));
    p.removeLine(idx);
    return joinCol;
}

bool Document::saveBinary(const char* fname) {
    ofstream out(fname, ios::binary);
    if (!out) return false;
    write(out);
    out.close();
    return true;
}

bool Document::loadBinary(const char* fname) {
    ifstream in(fname, ios::binary);
    if (!in) return false;
    read(in);
    in.close();
    return true;
}

void Document::write(ofstream& out) const {
    filename.write(out);
    int count = (int)chapters.size();
    out.write((char*)&count, sizeof(int));
    for (int i = 0; i < count; i++) chapters[i].write(out);
}

void Document::read(ifstream& in) {
    filename.read(in);
    int count;
    in.read((char*)&count, sizeof(int));
    chapters.clear();
    chapters.resize(count);
    for (int i = 0; i < count; i++) chapters[i].read(in);
}
