# Search Engine Architecture (v1)

## Goal

The goal of this project is to build a simple text-based search engine, inspired by the ideas in *Introduction to Information Retrieval* by Manning et al. For now, the focus is just on getting documents into the system properly. Indexing and ranking will come later.

---

## Step 1: Reading the Corpus

### What we do

First, we load a bunch of plain-text documents from the Reuters corpus. Each document gets a unique integer called a `docID`. We keep the full text of every document in memory and also store a mapping so we know which filename belongs to which `docID`.

### Why we do it

By separating document loading from indexing, we keep things simple and modular. Once the documents are loaded, the rest of the system can just work with `docID`s and document text, without worrying about file paths or where the files came from. This makes it easier to add indexing, ranking, and other features later.

### What we end up with

At the end of this step, we have:
- A list of documents stored as `(docID, content)` pairs
- An in-memory table that maps each `docID` to its original filename

This finishes the document ingestion part of the search engine. Everything else—tokenization, indexing, and ranking—will build on top of this.
