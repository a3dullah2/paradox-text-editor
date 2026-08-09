#include "MyString.h"

MyString::MyString() {
    len = 0;
    data = new char[1];
    data[0] = '\0';
}

MyString::MyString(const char* str) {
    len = 0;
    while (str[len] != '\0') len++;
    data = new char[len + 1];
    for (int i = 0; i < len; i++) data[i] = str[i];
    data[len] = '\0';
}

MyString::MyString(const MyString& other) {
    len = other.len;
    data = new char[len + 1];
    for (int i = 0; i < len; i++) data[i] = other.data[i];
    data[len] = '\0';
}

MyString::~MyString() {
    delete[] data;
}

MyString& MyString::operator=(const MyString& other) {
    if (this == &other) return *this;
    delete[] data;
    len = other.len;
    data = new char[len + 1];
    for (int i = 0; i < len; i++) data[i] = other.data[i];
    data[len] = '\0';
    return *this;
}

int MyString::getLength() const { return len; }
bool MyString::isEmpty() const { return len == 0; }

char MyString::getCharAt(int i) const {
    if (i < 0 || i >= len) return '\0';
    return data[i];
}

void MyString::setCharAt(int i, char ch) {
    if (i >= 0 && i < len) data[i] = ch;
}

const char* MyString::toCString() const { return data; }

void MyString::append(char ch) {
    char* bigger = new char[len + 2];
    for (int i = 0; i < len; i++) bigger[i] = data[i];
    bigger[len] = ch;
    bigger[len + 1] = '\0';
    delete[] data;
    data = bigger;
    len++;
}

void MyString::append(const MyString& other) {
    for (int i = 0; i < other.len; i++) append(other.data[i]);
}

void MyString::insertAt(int i, char ch) {
    if (i < 0) i = 0;
    if (i > len) i = len;
    char* bigger = new char[len + 2];
    for (int k = 0; k < i; k++) bigger[k] = data[k];
    bigger[i] = ch;
    for (int k = i; k < len; k++) bigger[k + 1] = data[k];
    bigger[len + 1] = '\0';
    delete[] data;
    data = bigger;
    len++;
}

void MyString::removeAt(int i) {
    if (i < 0 || i >= len) return;
    char* smaller = new char[len];
    for (int k = 0; k < i; k++) smaller[k] = data[k];
    for (int k = i + 1; k < len; k++) smaller[k - 1] = data[k];
    smaller[len - 1] = '\0';
    delete[] data;
    data = smaller;
    len--;
}

void MyString::clear() {
    delete[] data;
    len = 0;
    data = new char[1];
    data[0] = '\0';
}

void MyString::write(ofstream& out) const {
    out.write((char*)&len, sizeof(int));
    if (len > 0) out.write(data, len);
}

void MyString::read(ifstream& in) {
    in.read((char*)&len, sizeof(int));
    delete[] data;
    data = new char[len + 1];
    if (len > 0) in.read(data, len);
    data[len] = '\0';
}

ostream& operator<<(ostream& out, const MyString& s) {
    out << s.data;
    return out;
}
