#include "Chapters.h"

Chapters::Chapters() : title("Chapter 1") {
    sections.push_back(Sections());
}

const MyString& Chapters::getTitle() const { return title; }
int Chapters::getSectionCount() const { return (int)sections.size(); }
Sections& Chapters::getSection(int i) { return sections[i]; }

void Chapters::write(ofstream& out) const {
    title.write(out);
    int count = (int)sections.size();
    out.write((char*)&count, sizeof(int));
    for (int i = 0; i < count; i++) sections[i].write(out);
}

void Chapters::read(ifstream& in) {
    title.read(in);
    int count;
    in.read((char*)&count, sizeof(int));
    sections.clear();
    sections.resize(count);
    for (int i = 0; i < count; i++) sections[i].read(in);
}
