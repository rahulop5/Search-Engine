#include "CorpusReader.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <iostream>


using namespace std;
namespace fs = filesystem;

CorpusReader::CorpusReader(const string& path) {
    corpusPath = path;
    nextDocID = 0;
}

vector<Document> CorpusReader::readAllDocuments() {
    vector<Document> documents;

    for (const auto& entry : fs::directory_iterator(corpusPath)) {
        if (!entry.is_regular_file())
            continue;

        string filename = entry.path().filename().string();

        ifstream file(entry.path());
        if (!file.is_open()) {
            cerr << "Failed to open file: " << filename << endl;
            continue;
        }

        stringstream buffer;
        buffer << file.rdbuf();

        Document doc;
        doc.docID = nextDocID;
        doc.content = buffer.str();

        documents.push_back(doc);
        docIdToName[nextDocID] = filename;

        nextDocID++;
        file.close();
    }

    return documents;
}

const unordered_map<int, string>& CorpusReader::getDocTable() const {
    return docIdToName;
}
