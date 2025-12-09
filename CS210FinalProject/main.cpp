//
//  main.cpp
//  CS210FinalProject
//
//  Created by Joaquin McKinney on 12/8/25.
//

#include <iostream>
#include <limits>
#include "Library.h"
#include <vector>

using namespace std;

int main() {
    vector<LibraryItem*> library;
    string filename = "books.txt";

    // Load existing books from file
    loadFromFile(library, filename);

    // Build the hash table (ISBN -> Book*)
    ISBNMap isbnIndex;
    rebuildIsbnIndex(library, isbnIndex);

    // Queue-based holds
    HoldsMap holds;

    // Graph for recommendations
    GraphAdjList recGraph;

    int choice;
    do {
        cout << "\nLibrary Management System" << endl;
        cout << "1. Add a book" << endl;
        cout << "2. Edit a book" << endl;
        cout << "3. Delete a book" << endl;
        cout << "4. View all books (insertion order)" << endl;
        cout << "5. Sort books by year (selection sort)" << endl;   // <-- NEW
        cout << "6. Search book by ISBN (hash table)" << endl;
        cout << "7. View books sorted by title (tree)" << endl;
        cout << "8. Place hold on a book (queue)" << endl;
        cout << "9. Serve next hold for a book (queue)" << endl;
        cout << "10. Show holds for a book" << endl;
        cout << "11. Add recommendation between two books (graph)" << endl;
        cout << "12. Show related books (graph BFS)" << endl;
        cout << "13. Save and Exit" << endl;
        cout << "Enter your choice: ";

        // Robust integer input
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a number between 1 and 13: ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        try {
            switch (choice) {
                case 1:
                    addBook(library, isbnIndex);
                    break;
                case 2:
                    editBook(library, isbnIndex);
                    break;
                case 3:
                    deleteBook(library, isbnIndex);
                    break;
                case 4:
                    viewBooks(library);
                    break;
                case 5:
                    // Sorting algorithm: selection sort by year
                    selectionSortByYear(library);
                    cout << "Sorted list:" << endl;
                    viewBooks(library);
                    break;
                case 6:
                    searchByISBN(isbnIndex);
                    break;
                case 7: {
                    // Tree: build, display, then free
                    TitleTree root = buildTitleTree(library);
                    if (!root) {
                        cout << "No books in library to display." << endl;
                    } else {
                        cout << "Books sorted by title:" << endl;
                        viewBooksSortedByTitle(root);
                    }
                    deleteTitleTree(root);
                    break;
                }
                case 8:
                    placeHold(holds, isbnIndex);
                    break;
                case 9:
                    serveNextHold(holds, isbnIndex);
                    break;
                case 10:
                    showHoldsForBook(holds);
                    break;
                case 11:
                    addRecommendationEdge(recGraph, isbnIndex);
                    break;
                case 12:
                    showRelatedBooksBFS(recGraph, isbnIndex);
                    break;
                case 13:
                    saveToFile(library, filename);
                    cout << "Exiting the program. Library data saved to file." << endl;
                    break;
                default:
                    cout << "Invalid choice. Please try again." << endl;
            }
        } catch (const DuplicateISBNException& e) {
            cout << e.what() << endl;
        } catch (const exception& e) {
            cout << "An error occurred: " << e.what() << endl;
        }

    } while (choice != 13);

    // Free memory for books
    for (LibraryItem* item : library) {
        delete item;
    }

    return 0;
}

