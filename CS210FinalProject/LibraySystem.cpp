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
    // removes existing entries from isbn index to start fresh
    index.clear();
    // loops through every libraryitem* stored in the library vector
    for (auto* item : library) {
        //casts library item to book (casting converts one type to another type)
        Book* book = dynamic_cast<Book*>(item);
        // if cast succeeds
        if (book) {
            // use books isbn as key in index map
            // stores pointer to book as value
            //allows book to be looked up quickly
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

    // use isbn index to find book quickly
    // index.find(isbn) returns an iterator
    // if key exists, points to element in map, if not equals index.end()
    auto it = index.find(isbn);
    
    // if iterator equals index.end(), isbn was not founf in map
    if (it == index.end()) {
        cout << "Book not found." << endl;
        return;
    }

    // 'it' points to map entry if line is reached
    // 'it->second' is value part of pair, this is Book*
    Book* book = it->second;
    cout << "Editing book: " << book->title << endl;

    cout << "Enter new title: ";
    getline(cin, book->title);
    cout << "Enter new author: ";
    getline(cin, book->author);
    cout << "Enter new year: ";
    // if input isnt in, then fails
    while (!(cin >> book->year)) {
        //clears error flag on cin
        cin.clear();
        // gets rid of the rest of the line so it doesnt get hung up on bad input
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid year. Please enter a numeric value: ";
    }
    // ignores the leftover newline in the input buffer
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Book updated successfully." << endl;
}

// delete book
void deleteBook(vector<LibraryItem*>& library, ISBNMap& index) {
    string isbn;
    cout << "Enter ISBN of the book to delete: ";
    getline(cin, isbn);

    // looks up isbn in hash map
    auto mapIt = index.find(isbn);
    // if not found, tells the user and stops
    if (mapIt == index.end()) {
        cout << "Book not found." << endl;
        return;
    }

    // maoIt->second is value in the map entry, this is Book*
    Book* toDelete = mapIt->second;

    // remove book from vector
    for (auto vecIt = library.begin(); vecIt != library.end(); ++vecIt) {
        // *vecIt is a LibraryIten*, it compares addresses to find the same object
        if (*vecIt == toDelete) {
            // frees the heap-allocated Book object to avoid a memory leak
            delete *vecIt;
            // removes pointer from vector so it doesnt point to freed memory anymore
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

    // loops over every item in library vector by index
    for (size_t i = 0; i < library.size(); ++i) {
        // print a 1-based index (i+1)
        cout << i + 1 << ". ";
        // each element is a pointer to LibraryItem
        // calls DisplayDetails() function to show info
        library[i]->DisplayDetails();
    }
}

// load from file
void loadFromFile(vector<LibraryItem*>& library, const string& filename) {
    // open file for readin using input file stream
    ifstream inFile(filename);
    // check if file failed to open
    if (!inFile) {
        cout << "No existing library file found. Starting with an empty library." << endl;
        return;
    }

    // temp variable to hold data read from file
    string title, author, ISBN;
    int year;
    // reads book info in order
    while (getline(inFile, title) &&
           getline(inFile, author) &&
           getline(inFile, ISBN) &&
           (inFile >> year)) {
        inFile.ignore(numeric_limits<streamsize>::max(), '\n'); // discard rest of line
        
        // makes new book on heap and stores pointer in library vector
        library.push_back(new Book(title, author, ISBN, year));
    }

    // closes file when done
    inFile.close();
}

// save book objects from library to text file
void saveToFile(const vector<LibraryItem*>& library, const string& filename) {
    // opens output file stream to given filename
    // overwritten if already exists
    ofstream outFile(filename);
    // loops through every LibraryItem* in library vector
    for (const auto& item : library) {
        // treats libraryItem* as const Book*
        // if item is not a book, points to NULL
        const Book* book = dynamic_cast<const Book*>(item);
        // only writes if item is a book
        if (book) {
            outFile << book->title << endl
                    << book->author << endl
                    << book->ISBN << endl
                    << book->year << endl;
        }
    }
    // closes file
    outFile.close();
}

//Searching algorithm

// lookup a book by ISBN using the hash table
void searchByISBN(const ISBNMap& index) {
    string isbn;
    cout << "Enter ISBN to search for: ";
    getline(cin, isbn);

    // looks for isbn in index map
    auto it = index.find(isbn);
    // if iterator equals index.end(), keys not found on map
    if (it == index.end()) {
        cout << "Book not found." << endl;
        return;
    }

    cout << "Book found: ";
    // it->second is stored pointer to the book object
    it->second->DisplayDetails();
}

// Queue (Holds)

// places hold on book using isbn
void placeHold(HoldsMap& holds, const ISBNMap& index) {
    string isbn;
    cout << "Enter ISBN of the book to place a hold on: ";
    getline(cin, isbn);

    // looks up book in isbn index
    auto it = index.find(isbn);
    if (it == index.end()) {
        cout << "Book not found. Cannot place hold." << endl;
        return;
    }

    string name;
    cout << "Enter your name: ";
    getline(cin, name);

    // if isbn in queue, returns reference to it
    // if no entry, creates new empty queue for isbn
    holds[isbn].push(name);
    cout << "Hold placed for \"" << name << "\" on book: " << it->second->title << endl;
}

// fulfills next hold using isbn
void serveNextHold(HoldsMap& holds, const ISBNMap& index) {
    string isbn;
    cout << "Enter ISBN of the book to serve the next hold: ";
    getline(cin, isbn);

    // looks up holds queue using isbn
    auto it = holds.find(isbn);
    // if no entry for isbn, queue is empty.
    if (it == holds.end() || it->second.empty()) {
        cout << "No holds for this book." << endl;
        return;
    }

    // gets name of next person in queue
    string nextName = it->second.front();
    // removes person from queue
    it->second.pop();

    // looks up book using isbn
    auto bookIt = index.find(isbn);
    // if book exists in index, use title
    //if not, use placeholder string
    string title = (bookIt != index.end()) ? bookIt->second->title : "(Unknown Title)";

    cout << "Serving next hold: " << nextName
         << " gets the book \"" << title << "\"." << endl;
}

// shows list of people who have holds
void showHoldsForBook(const HoldsMap& holds) {
    string isbn;
    cout << "Enter ISBN to view holds: ";
    getline(cin, isbn);

    // looks up holds for isbn
    auto it = holds.find(isbn);
    if (it == holds.end() || it->second.empty()) {
        cout << "No holds for this book." << endl;
        return;
    }

    cout << "Holds for ISBN " << isbn << ":" << endl;

    // makes copy of queue to iterate through without changing og queue
    HoldQueue copy = it->second;
    int pos = 1;    // position counter for line
    while (!copy.empty()) {
        // shows current persin with position number
        cout << pos++ << ". " << copy.front() << endl;
        // moves next person in copied queue
        copy.pop();
    }
}

// Tree (BST by title)

// inserts book pointer into bst ordered by title
// root is reference to pointer too root node of tree
// book is book to be inserted
void insertTitleNode(TitleTree& root, Book* book) {
    // if current subtree is empty, create new node
    if (root == nullptr) {
        root = new TitleNode(book);  // stores Book* and left/right children
        return;
    }
    // compares book titles w current node book title
    // determines if goes left or right
    if (book->title < root->book->title) {
        // if new title < curr node title, goes left
        insertTitleNode(root->left, book);
    } else {
        // if new title > curr node title, goes right
        insertTitleNode(root->right, book);
    }
}

// builds bst of titles from items in 'library'
// returns root pointer of newly built tree
TitleTree buildTitleTree(const vector<LibraryItem*>& library) {
    // start w empty tree
    TitleTree root = nullptr;
    // loop through every LibraryItem* in library
    for (auto* item : library) {
        // if item points to book, not null
        Book* book = dynamic_cast<Book*>(item);
        // only inserts actual books into title tree
        if (book) {
            insertTitleNode(root, book);
        }
    }
    return root;
}

// recursively displays all books in title tree sorted by alphabetical order
void viewBooksSortedByTitle(TitleTree root) {
    // base case: do nothing if empty
    if (!root) return;
    // visit left subtree
    viewBooksSortedByTitle(root->left);
    // visit curr node, show book details
    root->book->DisplayDetails();
    // visit right subtree
    viewBooksSortedByTitle(root->right);
}

// recursivey deletes all nodes in tree to free memory
// only deletes TitleNode objects, not book objects
void deleteTitleTree(TitleTree root) {
    // do nothing if empty
    if (!root) return;
    // delete nodes in left subtree
    deleteTitleTree(root->left);
    // delete nodes in right subtree
    deleteTitleTree(root->right);
    delete root;   // delete nodes, NOT books
}

// graph (recommendations)

// adds recomendations by isbn, uses undirect graph
// if a relates to b, b relates to a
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

    // if neither isbn is found, error
    if (it1 == index.end() || it2 == index.end()) {
        cout << "Both ISBNs must exist in the library to add a recommendation edge." << endl;
        return;
    }

    // undirected edge,  A <-> B
    graph[isbn1].push_back(isbn2);
    graph[isbn2].push_back(isbn1);

    cout << "Added recommendation between \"" << it1->second->title
         << "\" and \"" << it2->second->title << "\"." << endl;
}

// breadth first search over recommendation graph
// starts from given isbn, shows related books in bfs order
void showRelatedBooksBFS(const GraphAdjList& graph, const ISBNMap& index) {
    string startIsbn;
    cout << "Enter ISBN to see related books: ";
    getline(cin, startIsbn);

    // checks if isbn shows in recommendations
    auto it = graph.find(startIsbn);
    if (it == graph.end()) {
        cout << "No recommendations recorded for this book." << endl;
        return;
    }

    // visited keeps track of isbn already seen
    unordered_set<string> visited;
    // bfs queue, holds isbn still needed to process
    queue<string> q;

    // initialize bfs by marking start node as visited and enqueing it
    visited.insert(startIsbn);
    q.push(startIsbn);

    cout << "Books related to ISBN " << startIsbn << " (BFS order):" << endl;

    // bfs loop, process until no more nodes in queue
    while (!q.empty()) {
        // gets next isbn from front of queue
        string current = q.front();
        q.pop();

        // looks up curr isbn in index to print details
        auto bookIt = index.find(current);
        if (bookIt != index.end()) {
            cout << "- ";
            bookIt->second->DisplayDetails();
        }

        // gets adjacent list for isbn from graph
        auto adjIt = graph.find(current);
        if (adjIt == graph.end()) continue; // continue bfs if no neighbors

        // for each neighbor isbn, if not visited, marks as visited then adds to queue
        for (const string& neighbor : adjIt->second) {
            if (!visited.count(neighbor)) {
                visited.insert(neighbor);
                q.push(neighbor);
            }
        }
    }
}

// Sorting algorithm (Selection Sort by year) 

// sorts library in ascending orer by book year
void selectionSortByYear(vector<LibraryItem*>& library) {
    // gets number of items in library, cast to int for loops
    int n = static_cast<int>(library.size());
    // outer loop: position i will place next sallest year
    for (int i = 0; i < n - 1; ++i) {
        // assumes min element is at i to start
        int minIndex = i;
        // treats item at position i as Book* to access year
        Book* minBook = dynamic_cast<Book*>(library[i]);

        // inner loop: looks thorugh unsorted part (i+1 to n-1) to find smallest year
        for (int j = i + 1; j < n; ++j) {
            // treats item at position j as Book*
            Book* currentBook = dynamic_cast<Book*>(library[j]);
            // only compares if both books are valid Boo objects
            if (currentBook && minBook) {
                // if curr book year is < curr minimum, update minIndex and minBook to this positio
                if (currentBook->year < minBook->year) {
                    minIndex = j;
                    minBook = currentBook;
                }
            }
        }

        // after looking through array, if smaller year found at another index than i, swap elements
        if (minIndex != i) {
            swap(library[i], library[minIndex]);
        }
    }

    cout << "Library sorted by year (ascending) using selection sort." << endl;
}

