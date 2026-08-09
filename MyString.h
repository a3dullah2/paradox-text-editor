#include <iostream>
#include <fstream>
using namespace std;

class MyString {
private:
    char* data;
    int len;
public:
    MyString();
    MyString(const char* str);
    MyString(const MyString& other);
    ~MyString();
    MyString& operator=(const MyString& other);

    int getLength() const;
    bool isEmpty() const;
    char getCharAt(int i) const;
    void setCharAt(int i, char ch);
    const char* toCString() const;

    void append(char ch);
    void append(const MyString& other);
    void insertAt(int i, char ch);
    void removeAt(int i);
    void clear();

    void write(ofstream& out) const;
    void read(ifstream& in);

    friend ostream& operator<<(ostream& out, const MyString& s);
};
