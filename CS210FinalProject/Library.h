//
//  Library.h
//  CS210FinalProject
//
//  Created by Joaquin McKinney on 12/8/25.
//

#ifndef Library_h
#define Library_h

#include <string>
#include <vector>
#include <exception>
#include <unordered_map>   // hash table + maps
#include <queue>           // queue for holds
#include <algorithm>


using namespace std;

// exception

class DuplicateISBNException : public exception {
public:
    const char* what() const noexcept override {
        return "Duplicate ISBN detected. Book not added.";
    }
};

//base class

class LibraryItem {
public:
    string title;
    int year;

    LibraryItem(string t, int y) : title(t), year(y) {}
    virtual void DisplayDetails() const = 0;
    virtual ~LibraryItem() {};
};

// Forward declaration to use Book* in aliases
class Book;

//  List, Hash, Queue, Graph, Tree

// Hash table: ISBN -> Book*
using ISBNMap = unordered_map<string, Book*>;

// Queue-based hold list: ISBN -> queue of patron names
using HoldQueue = queue<string>;
using HoldsMap  = unordered_map<string, HoldQueue>;

// Graph adjacency list: ISBN -> list of related ISBNs
using GraphAdjList = unordered_map<string, vector<string>>;

// Tree node for BST sorted by title
struct TitleNode {
    Book* book;
    TitleNode* left;
    TitleNode* right;

    TitleNode(Book* b) : book(b), left(nullptr), right(nullptr) {}
};

using TitleTree = TitleNode*;

// derived Book class

class Book : public LibraryItem {
public:
    string author;
    string ISBN;

    Book(string t, string a, string i, int y);
    bool operator==(const Book& other) const;
    void DisplayDetails() const override;
};

// Hash-table helpers

void rebuildIsbnIndex(const vector<LibraryItem*>& library, ISBNMap& index);
bool isDuplicate(const ISBNMap& index, const Book& newBook);

void addBook(vector<LibraryItem*>& library, ISBNMap& index);
void editBook(vector<LibraryItem*>& library, ISBNMap& index);
void deleteBook(vector<LibraryItem*>& library, ISBNMap& index);

// View & file I/O

void viewBooks(const vector<LibraryItem*>& library);
void loadFromFile(vector<LibraryItem*>& library, const string& filename);
void saveToFile(const vector<LibraryItem*>& library, const string& filename);

//  Searching algorithm

void searchByISBN(const ISBNMap& index);

// Queue

void placeHold(HoldsMap& holds, const ISBNMap& index);
void serveNextHold(HoldsMap& holds, const ISBNMap& index);
void showHoldsForBook(const HoldsMap& holds);

//Tree: books sorted by title

TitleTree buildTitleTree(const vector<LibraryItem*>& library);
void insertTitleNode(TitleTree& root, Book* book);
void viewBooksSortedByTitle(TitleTree root);
void deleteTitleTree(TitleTree root);

//  Graph: recommendations

void addRecommendationEdge(GraphAdjList& graph, const ISBNMap& index);
void showRelatedBooksBFS(const GraphAdjList& graph, const ISBNMap& index);


// Sorting algorithm: selection sort by year

void selectionSortByYear(vector<LibraryItem*>& library);

#endif


