#include <vector>
#include "Sections.h"
using namespace std;

class Chapters {
private:
    MyString title;
    vector<Sections> sections;
public:
    Chapters();
    const MyString& getTitle() const;
    int getSectionCount() const;
    Sections& getSection(int i);
    void write(ofstream& out) const;
    void read(ifstream& in);
};
