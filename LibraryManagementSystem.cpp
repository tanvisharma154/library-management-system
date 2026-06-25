#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

// Book class (OOP)
class Book {
public:
    int id;
    string name;
    string author;

    void input() {
        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Book Name: ";
        getline(cin, name);

        cout << "Enter Author Name: ";
        getline(cin, author);
    }

    void display() {
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Author: " << author << endl;
        cout << "----------------------" << endl;
    }
};

// Function to add book
void addBook() {
    Book b;
    ofstream file("library.txt", ios::app);

    b.input();

    file << b.id << endl;
    file << b.name << endl;
    file << b.author << endl;

    file.close();

    cout << "Book added successfully!\n\n";
}

// Function to view books
void viewBooks() {
    ifstream file("library.txt");

    Book b;

    while (file >> b.id) {
        file.ignore();
        getline(file, b.name);
        getline(file, b.author);

        b.display();
    }

    file.close();
}

// Function to search book
void searchBook() {
    int searchId;
    cout << "Enter Book ID to search: ";
    cin >> searchId;

    ifstream file("library.txt");
    Book b;
    bool found = false;

    while (file >> b.id) {
        file.ignore();
        getline(file, b.name);
        getline(file, b.author);

        if (b.id == searchId) {
            cout << "Book found:\n";
            b.display();
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Book not found\n";

    file.close();
}

// Function to delete book
void deleteBook() {
    int deleteId;
    cout << "Enter Book ID to delete: ";
    cin >> deleteId;

    ifstream file("library.txt");
    ofstream temp("temp.txt");

    Book b;
    bool found = false;

    while (file >> b.id) {
        file.ignore();
        getline(file, b.name);
        getline(file, b.author);

        if (b.id != deleteId) {
            temp << b.id << endl;
            temp << b.name << endl;
            temp << b.author << endl;
        }
        else {
            found = true;
        }
    }

    file.close();
    temp.close();

    remove("library.txt");
    rename("temp.txt", "library.txt");

    if (found)
        cout << "Book deleted successfully\n";
    else
        cout << "Book not found\n";
}

// Main function
int main() {
    int choice;

    while (true) {
        cout << "\n===== Library Management System =====\n";
        cout << "1. Add Book\n";
        cout << "2. View Books\n";
        cout << "3. Search Book\n";
        cout << "4. Delete Book\n";
        cout << "5. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            addBook();
            break;

        case 2:
            viewBooks();
            break;

        case 3:
            searchBook();
            break;

        case 4:
            deleteBook();
            break;

        case 5:
            cout << "Exiting...\n";
            return 0;

        default:
            cout << "Invalid choice\n";
        }
    }
}