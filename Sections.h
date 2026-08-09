#include <vector>
#include "Paragraph.h"
using namespace std;

class Sections {
private:
    MyString title;
    vector<Paragraph> paragraphs;
public:
    Sections();
    const MyString& getTitle() const;
    int getParagraphCount() const;
    Paragraph& getParagraph(int i);
    void write(ofstream& out) const;
    void read(ifstream& in);
};
