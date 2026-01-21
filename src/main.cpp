#include <iostream>
#include "CorpusReader.h"

using namespace std;

int main() {
    CorpusReader reader("corpus");

    vector<Document> docs = reader.readAllDocuments();

    cout << "Total documents read: " << docs.size() << endl;

    for (int i = 0; i < min(3, (int)docs.size()); i++) {
        cout << "DocID: " << docs[i].docID << endl;
        cout << docs[i].content.substr(0, 200) << endl;
        cout << "------------------------" << endl;
    }

    return 0;
}
