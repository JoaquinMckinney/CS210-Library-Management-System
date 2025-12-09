//
//  LibrarySystem.cpp
//  CS210FinalProject
//
//  Created by Joaquin McKinney on 12/8/25.
//

#include "Library.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <unordered_set>   // for BFS visited set

using namespace std;

//  Book methods

// Book constructor
Book::Book(string t, string a, string i, int y)
    : LibraryItem(t, y), author(a), ISBN(i) {}

// Compare books by ISBN
bool Book::operator==(const Book& other) const {
    return ISBN == other.ISBN;
}

// book details
void Book::DisplayDetails() const {
    cout << "Title: " << title
         << ", Author: " << author
         << ", ISBN: " << ISBN
         << ", Year: " << year << endl;
}

//  Hash-table helpers

// Rebuild the ISBN index from the current library
void rebuildIsbnIndex(const vector<LibraryItem*>& library, ISBNMap& index) {
    index.clear();
    for (auto* item : library) {
        Book* book = dynamic_cast<Book*>(item);
        if (book) {
            index[book->ISBN] = book;
        }
    }
}

// Check for duplicate using the hash table
bool isDuplicate(const ISBNMap& index, const Book& newBook) {
    return index.find(newBook.ISBN) != index.end();
}

//  CRUD (Create, Read, Update, Delete) operations (using ISBNMap)

// add book
void addBook(vector<LibraryItem*>& library, ISBNMap& index) {
    string title, author, ISBN;
    int year;

    cout << "Enter Book Title: ";
    getline(cin, title);
    cout << "Enter Author: ";
    getline(cin, author);
    cout << "Enter ISBN: ";
    getline(cin, ISBN);
    cout << "Enter Year: ";
    while (!(cin >> year)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid year. Please enter a numeric value: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    Book* newBook = new Book(title, author, ISBN, year);

    if (isDuplicate(index, *newBook)) {
        delete newBook;
        throw DuplicateISBNException();
    }

    library.push_back(newBook);
    index[newBook->ISBN] = newBook;  // keep hash table in sync

    cout << "Book added successfully!" << endl;
}

// edit book
void editBook(vector<LibraryItem*>& library, ISBNMap& index) {
    (void)library; // library not needed for lookup, but kept for symmetry

    string isbn;
    cout << "Enter ISBN of the book to edit: ";
    getline(cin, isbn);

    auto it = index.find(isbn);
    if (it == index.end()) {
        cout << "Book not found." << endl;
        return;
    }

    Book* book = it->second;
    cout << "Editing book: " << book->title << endl;

    cout << "Enter new title: ";
    getline(cin, book->title);
    cout << "Enter new author: ";
    getline(cin, book->author);
    cout << "Enter new year: ";
    while (!(cin >> book->year)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid year. Please enter a numeric value: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Book updated successfully." << endl;
}

// delete book
void deleteBook(vector<LibraryItem*>& library, ISBNMap& index) {
    string isbn;
    cout << "Enter ISBN of the book to delete: ";
    getline(cin, isbn);

    auto mapIt = index.find(isbn);
    if (mapIt == index.end()) {
        cout << "Book not found." << endl;
        return;
    }

    Book* toDelete = mapIt->second;

    // remove from vector
    for (auto vecIt = library.begin(); vecIt != library.end(); ++vecIt) {
        if (*vecIt == toDelete) {
            delete *vecIt;
            library.erase(vecIt);
            break;
        }
    }

    // remove from hash table
    index.erase(mapIt);

    cout << "Book deleted successfully!" << endl;
}

//  View & I/O
// view all books (insertion order)
void viewBooks(const vector<LibraryItem*>& library) {
    if (library.empty()) {
        cout << "Library is empty." << endl;
        return;
    }

    for (size_t i = 0; i < library.size(); ++i) {
        cout << i + 1 << ". ";
        library[i]->DisplayDetails();
    }
}

// load from file
void loadFromFile(vector<LibraryItem*>& library, const string& filename) {
    ifstream inFile(filename);
    if (!inFile) {
        cout << "No existing library file found. Starting with an empty library." << endl;
        return;
    }

    string title, author, ISBN;
    int year;
    while (getline(inFile, title) &&
           getline(inFile, author) &&
           getline(inFile, ISBN) &&
           (inFile >> year)) {
        inFile.ignore(numeric_limits<streamsize>::max(), '\n'); // discard rest of line
        library.push_back(new Book(title, author, ISBN, year));
    }

    inFile.close();
}

// save
void saveToFile(const vector<LibraryItem*>& library, const string& filename) {
    ofstream outFile(filename);
    for (const auto& item : library) {
        const Book* book = dynamic_cast<const Book*>(item);
        if (book) {
            outFile << book->title << endl
                    << book->author << endl
                    << book->ISBN << endl
                    << book->year << endl;
        }
    }
    outFile.close();
}

//Searching algorithm

// lookup a book by ISBN using the hash table
void searchByISBN(const ISBNMap& index) {
    string isbn;
    cout << "Enter ISBN to search for: ";
    getline(cin, isbn);

    auto it = index.find(isbn);
    if (it == index.end()) {
        cout << "Book not found." << endl;
        return;
    }

    cout << "Book found: ";
    it->second->DisplayDetails();
}

// Queue (Holds)

void placeHold(HoldsMap& holds, const ISBNMap& index) {
    string isbn;
    cout << "Enter ISBN of the book to place a hold on: ";
    getline(cin, isbn);

    auto it = index.find(isbn);
    if (it == index.end()) {
        cout << "Book not found. Cannot place hold." << endl;
        return;
    }

    string name;
    cout << "Enter your name: ";
    getline(cin, name);

    holds[isbn].push(name);
    cout << "Hold placed for \"" << name << "\" on book: " << it->second->title << endl;
}

void serveNextHold(HoldsMap& holds, const ISBNMap& index) {
    string isbn;
    cout << "Enter ISBN of the book to serve the next hold: ";
    getline(cin, isbn);

    auto it = holds.find(isbn);
    if (it == holds.end() || it->second.empty()) {
        cout << "No holds for this book." << endl;
        return;
    }

    string nextName = it->second.front();
    it->second.pop();

    auto bookIt = index.find(isbn);
    string title = (bookIt != index.end()) ? bookIt->second->title : "(Unknown Title)";

    cout << "Serving next hold: " << nextName
         << " gets the book \"" << title << "\"." << endl;
}

void showHoldsForBook(const HoldsMap& holds) {
    string isbn;
    cout << "Enter ISBN to view holds: ";
    getline(cin, isbn);

    auto it = holds.find(isbn);
    if (it == holds.end() || it->second.empty()) {
        cout << "No holds for this book." << endl;
        return;
    }

    cout << "Holds for ISBN " << isbn << ":" << endl;

    // Copy queue to display without modifying original
    HoldQueue copy = it->second;
    int pos = 1;
    while (!copy.empty()) {
        cout << pos++ << ". " << copy.front() << endl;
        copy.pop();
    }
}

// Tree (BST by title)

void insertTitleNode(TitleTree& root, Book* book) {
    if (root == nullptr) {
        root = new TitleNode(book);
        return;
    }
    if (book->title < root->book->title) {
        insertTitleNode(root->left, book);
    } else {
        insertTitleNode(root->right, book);
    }
}

TitleTree buildTitleTree(const vector<LibraryItem*>& library) {
    TitleTree root = nullptr;
    for (auto* item : library) {
        Book* book = dynamic_cast<Book*>(item);
        if (book) {
            insertTitleNode(root, book);
        }
    }
    return root;
}

void viewBooksSortedByTitle(TitleTree root) {
    if (!root) return;
    viewBooksSortedByTitle(root->left);
    root->book->DisplayDetails();
    viewBooksSortedByTitle(root->right);
}

void deleteTitleTree(TitleTree root) {
    if (!root) return;
    deleteTitleTree(root->left);
    deleteTitleTree(root->right);
    delete root;   // delete nodes, NOT books
}

// graph (recommendations)

void addRecommendationEdge(GraphAdjList& graph, const ISBNMap& index) {
    string isbn1, isbn2;

    cout << "Enter first ISBN (book A): ";
    getline(cin, isbn1);
    cout << "Enter second ISBN (book B): ";
    getline(cin, isbn2);

    if (isbn1 == isbn2) {
        cout << "Cannot relate a book to itself." << endl;
        return;
    }

    auto it1 = index.find(isbn1);
    auto it2 = index.find(isbn2);

    if (it1 == index.end() || it2 == index.end()) {
        cout << "Both ISBNs must exist in the library to add a recommendation edge." << endl;
        return;
    }

    // undirected edge: A <-> B
    graph[isbn1].push_back(isbn2);
    graph[isbn2].push_back(isbn1);

    cout << "Added recommendation between \"" << it1->second->title
         << "\" and \"" << it2->second->title << "\"." << endl;
}

void showRelatedBooksBFS(const GraphAdjList& graph, const ISBNMap& index) {
    string startIsbn;
    cout << "Enter ISBN to see related books: ";
    getline(cin, startIsbn);

    auto it = graph.find(startIsbn);
    if (it == graph.end()) {
        cout << "No recommendations recorded for this book." << endl;
        return;
    }

    unordered_set<string> visited;
    queue<string> q;

    visited.insert(startIsbn);
    q.push(startIsbn);

    cout << "Books related to ISBN " << startIsbn << " (BFS order):" << endl;

    while (!q.empty()) {
        string current = q.front();
        q.pop();

        auto bookIt = index.find(current);
        if (bookIt != index.end()) {
            cout << "- ";
            bookIt->second->DisplayDetails();
        }

        auto adjIt = graph.find(current);
        if (adjIt == graph.end()) continue;

        for (const string& neighbor : adjIt->second) {
            if (!visited.count(neighbor)) {
                visited.insert(neighbor);
                q.push(neighbor);
            }
        }
    }
}

// Sorting algorithm (Selection Sort by year) 

void selectionSortByYear(vector<LibraryItem*>& library) {
    int n = static_cast<int>(library.size());
    for (int i = 0; i < n - 1; ++i) {
        int minIndex = i;
        Book* minBook = dynamic_cast<Book*>(library[i]);

        for (int j = i + 1; j < n; ++j) {
            Book* currentBook = dynamic_cast<Book*>(library[j]);
            if (currentBook && minBook) {
                if (currentBook->year < minBook->year) {
                    minIndex = j;
                    minBook = currentBook;
                }
            }
        }

        if (minIndex != i) {
            swap(library[i], library[minIndex]);
        }
    }

    cout << "Library sorted by year (ascending) using selection sort." << endl;
}

