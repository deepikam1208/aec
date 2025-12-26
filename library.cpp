#include <iostream>
#include <fstream>
#include <windows.h>
#include <string>

using namespace std;


void addBook() {
    int id, qty;
    char name[50];

    MessageBox(NULL, "Add Book Window", "Library System", MB_OK);

    cout << "Enter Book ID: ";
    cin >> id;
    cin.ignore();

    cout << "Enter Book Name: ";
    cin.getline(name, 50);

    cout << "Enter Quantity: ";
    cin >> qty;

    ofstream file("books.txt", ios::app);
    file << id << "," << name << "," << qty << endl;
    file.close();

    MessageBox(NULL, "Book Added Successfully", "Success", MB_OK);
}


void viewBooks() {
    ifstream file("books.txt");
    string line;

    MessageBox(NULL, "Books List (Console)", "Library System", MB_OK);

    cout << "\n--- Books ---\n";
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();
}


void issueBook() {
    string roll, studentName, issueDate, dueDate;
    int bookId;

    MessageBox(NULL, "Issue Book Window", "Library System", MB_OK);

    cin.ignore();
    cout << "Enter Roll No: ";
    getline(cin, roll);

    cout << "Enter Student Name: ";
    getline(cin, studentName);

    cout << "Enter Book ID: ";
    cin >> bookId;
    cin.ignore();

    cout << "Enter Issue Date (YYYY-MM-DD): ";
    getline(cin, issueDate);

    cout << "Enter Due Date (YYYY-MM-DD): ";
    getline(cin, dueDate);

    ofstream file("students.txt", ios::app);
    file << roll << "," << studentName << "," << bookId << ","
         << issueDate << "," << dueDate << endl;
    file.close();

    MessageBox(NULL, "Book Issued Successfully", "Success", MB_OK);
}


void viewIssuedBooks() {
    ifstream file("students.txt");
    string line;

    MessageBox(NULL, "Issued Books List (Console)", "Library System", MB_OK);

    cout << "\n--- Issued Books ---\n";
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();
}


void returnBook() {
    string roll, line;
    bool found = false;

    cin.ignore();
    cout << "Enter Roll No to Return Book: ";
    getline(cin, roll);

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    while (getline(file, line)) {
        if (line.find(roll) == string::npos) {
            temp << line << endl;
        } else {
            found = true;
        }
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found) {
        MessageBox(NULL, "Book Returned Successfully", "Return", MB_OK);
    } else {
        MessageBox(NULL, "Record Not Found", "Error", MB_OK);
    }
}


int main() {
    int choice;

    MessageBox(NULL, "Welcome to Library Management System", "Library System", MB_OK);

    do {
        cout << "\n===== LIBRARY MENU =====\n";
        cout << "1. Add Book\n";
        cout << "2. View Books\n";
        cout << "3. Issue Book\n";
        cout << "4. View Issued Books\n";
        cout << "5. Return Book\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addBook(); break;
            case 2: viewBooks(); break;
            case 3: issueBook(); break;
            case 4: viewIssuedBooks(); break;
            case 5: returnBook(); break;
            case 6:
                MessageBox(NULL, "Exiting System", "Exit", MB_OK);
                break;
            default:
                MessageBox(NULL, "Invalid Choice", "Error", MB_OK);
        }

    } while (choice != 6);

    return 0;
}

