#include "Line.h"

Line::Line() {}
Line::Line(const char* text) : content(text) {}

int Line::getLength() const { return content.getLength(); }
char Line::getCharAt(int i) const { return content.getCharAt(i); }
void Line::insertChar(int i, char ch) { content.insertAt(i, ch); }
void Line::deleteChar(int i) { content.removeAt(i); }
void Line::appendChar(char ch) { content.append(ch); }
void Line::setCharAt(int i, char ch) { content.setCharAt(i, ch); }
const MyString& Line::getContent() const { return content; }
void Line::setContent(const char* text) { content = MyString(text); }

void Line::write(ofstream& out) const { content.write(out); }
void Line::read(ifstream& in) { content.read(in); }
