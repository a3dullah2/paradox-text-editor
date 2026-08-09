#include "MyString.h"

class Line {
private:
    MyString content;
public:
    Line();
    Line(const char* text);
    int getLength() const;
    char getCharAt(int i) const;
    void insertChar(int i, char ch);
    void deleteChar(int i);
    void appendChar(char ch);
    void setCharAt(int i, char ch);
    const MyString& getContent() const;
    void setContent(const char* text);
    void write(ofstream& out) const;
    void read(ifstream& in);
};
