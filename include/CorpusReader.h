#ifndef CORPUS_READER_H
#define CORPUS_READER_H

#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

struct Document {
    int docID;
    string content;
};

class CorpusReader {
private:
    string corpusPath;
    int nextDocID;
    unordered_map<int, string> docIdToName;

public:
    CorpusReader(const string& path);

    vector<Document> readAllDocuments();

    const unordered_map<int, string>& getDocTable() const;
};

#endif
