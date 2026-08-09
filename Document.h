#include <vector>
#include "Chapters.h"
using namespace std;

class Document {
private:
    MyString filename;
    vector<Chapters> chapters;
public:
    Document();
    const MyString& getFilename() const;
    void setFilename(const char* name);
    Paragraph& getActive();
    int getTotalLines();
    Line* getLine(int idx);
    void deleteLineAt(int idx);
    void insertLineAfter(int idx);
    void insertLineBefore(int idx);
    void splitLineAt(int idx, int col);
    int joinLineWithPrevious(int idx);
    bool saveBinary(const char* fname);
    bool loadBinary(const char* fname);
    void write(ofstream& out) const;
    void read(ifstream& in);
};
