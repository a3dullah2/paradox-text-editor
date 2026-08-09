#include "Sections.h"

Sections::Sections() : title("Section 1") {
    paragraphs.push_back(Paragraph());
}

const MyString& Sections::getTitle() const { return title; }
int Sections::getParagraphCount() const { return (int)paragraphs.size(); }
Paragraph& Sections::getParagraph(int i) { return paragraphs[i]; }

void Sections::write(ofstream& out) const {
    title.write(out);
    int count = (int)paragraphs.size();
    out.write((char*)&count, sizeof(int));
    for (int i = 0; i < count; i++) paragraphs[i].write(out);
}

void Sections::read(ifstream& in) {
    title.read(in);
    int count;
    in.read((char*)&count, sizeof(int));
    paragraphs.clear();
    paragraphs.resize(count);
    for (int i = 0; i < count; i++) paragraphs[i].read(in);
}
