
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Maximum records
const int MAX_BOOKS = 2000;
const int MAX_STUDENTS = 1000;
const int MAX_ISSUES = 5000;

// Book structure
struct Book {
    string id;
    string title;
    string author;
    int totalCopies;
    int availableCopies;
};

// Student structure
struct Student {
    string regNo;
    string name;
};

// Issue structure
struct Issue {
    string bookID;
    string studentReg;
    string issueDate;
    string dueDate;
    bool returned;
};

// Arrays
Book books[MAX_BOOKS];
Student students[MAX_STUDENTS];
Issue issues[MAX_ISSUES];

// Counters
int bookCount = 0;
int studentCount = 0;
int issueCount = 0;

// Function declarations
void loadData();
void saveData();

void addBook();
void displayBooks();
void searchBook();
void updateBook();
void deleteBook();

void registerStudent();
void displayStudents();

void issueBook();
void returnBook();
void displayIssuedBooks();

int findBook(string id);
int findStudent(string reg);

int readNumber(string message);
void mainMenu();


// Find book
int findBook(string id) {
    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == id) {
            return i;
        }
    }

    return -1;
}


// Find student
int findStudent(string reg) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].regNo == reg) {
            return i;
        }
    }

    return -1;
}


// Read a number
int readNumber(string message) {
    int number;

    cout << message;

    while (!(cin >> number)) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Invalid input. Enter a number: ";
    }

    cin.ignore(1000, '\n');

    return number;
}


// Save all data
void saveData() {

    // Save books
    ofstream bookFile("books.txt");

    for (int i = 0; i < bookCount; i++) {
        bookFile << books[i].id << endl;
        bookFile << books[i].title << endl;
        bookFile << books[i].author << endl;
        bookFile << books[i].totalCopies << endl;
        bookFile << books[i].availableCopies << endl;
    }

    bookFile.close();


    // Save students
    ofstream studentFile("students.txt");

    for (int i = 0; i < studentCount; i++) {
        studentFile << students[i].regNo << endl;
        studentFile << students[i].name << endl;
    }

    studentFile.close();


    // Save issue records
    ofstream issueFile("issues.txt");

    for (int i = 0; i < issueCount; i++) {
        issueFile << issues[i].bookID << endl;
        issueFile << issues[i].studentReg << endl;
        issueFile << issues[i].issueDate << endl;
        issueFile << issues[i].dueDate << endl;
        issueFile << issues[i].returned << endl;
    }

    issueFile.close();
}


// Load all data
void loadData() {

    // Load books
    ifstream bookFile("books.txt");

    while (bookCount < MAX_BOOKS &&
        getline(bookFile, books[bookCount].id)) {

        if (!getline(bookFile, books[bookCount].title))
            break;

        if (!getline(bookFile, books[bookCount].author))
            break;

        if (!(bookFile >> books[bookCount].totalCopies))
            break;

        if (!(bookFile >> books[bookCount].availableCopies))
            break;

        bookFile.ignore(1000, '\n');

        bookCount++;
    }

    bookFile.close();


    // Load students
    ifstream studentFile("students.txt");

    while (studentCount < MAX_STUDENTS &&
        getline(studentFile, students[studentCount].regNo)) {

        if (!getline(studentFile, students[studentCount].name))
            break;

        studentCount++;
    }

    studentFile.close();


    // Load issue records
    ifstream issueFile("issues.txt");

    while (issueCount < MAX_ISSUES &&
        getline(issueFile, issues[issueCount].bookID)) {

        if (!getline(issueFile, issues[issueCount].studentReg))
            break;

        if (!getline(issueFile, issues[issueCount].issueDate))
            break;

        if (!getline(issueFile, issues[issueCount].dueDate))
            break;

        if (!(issueFile >> issues[issueCount].returned))
            break;

        issueFile.ignore(1000, '\n');

        issueCount++;
    }

    issueFile.close();
}


// Add book
void addBook() {

    if (bookCount >= MAX_BOOKS) {
        cout << "Book storage is full.\n";
        return;
    }

    Book b;

    cout << "\nEnter Book ID: ";
    getline(cin, b.id);

    if (b.id == "" || findBook(b.id) != -1) {
        cout << "Invalid or duplicate Book ID.\n";
        return;
    }

    cout << "Enter Book Title: ";
    getline(cin, b.title);

    cout << "Enter Author Name: ";
    getline(cin, b.author);

    b.totalCopies = readNumber("Enter Total Copies: ");

    if (b.totalCopies <= 0) {
        cout << "Copies must be greater than zero.\n";
        return;
    }

    b.availableCopies = b.totalCopies;

    books[bookCount] = b;
    bookCount++;

    saveData();

    cout << "Book added successfully.\n";
}


// Display books
void displayBooks() {

    if (bookCount == 0) {
        cout << "No books available.\n";
        return;
    }

    cout << "\n========== BOOK RECORDS ==========\n";

    for (int i = 0; i < bookCount; i++) {

        cout << "\nBook ID: " << books[i].id;
        cout << "\nTitle: " << books[i].title;
        cout << "\nAuthor: " << books[i].author;
        cout << "\nTotal Copies: " << books[i].totalCopies;
        cout << "\nAvailable Copies: " << books[i].availableCopies;
        cout << "\n----------------------------------\n";
    }
}


// Search book
void searchBook() {

    string id;

    cout << "Enter Book ID: ";
    getline(cin, id);

    int index = findBook(id);

    if (index == -1) {
        cout << "Book not found.\n";
        return;
    }

    cout << "\nBook Found!\n";
    cout << "Book ID: " << books[index].id << endl;
    cout << "Title: " << books[index].title << endl;
    cout << "Author: " << books[index].author << endl;
    cout << "Total Copies: " << books[index].totalCopies << endl;
    cout << "Available Copies: " << books[index].availableCopies << endl;
}


// Update book
void updateBook() {

    string id;

    cout << "Enter Book ID to update: ";
    getline(cin, id);

    int index = findBook(id);

    if (index == -1) {
        cout << "Book not found.\n";
        return;
    }

    string newTitle;
    string newAuthor;

    cout << "Enter New Title: ";
    getline(cin, newTitle);

    cout << "Enter New Author: ";
    getline(cin, newAuthor);

    int borrowed = books[index].totalCopies -
        books[index].availableCopies;

    int newTotal = readNumber("Enter New Total Copies: ");

    if (newTotal < borrowed || newTotal <= 0) {
        cout << "Invalid number of copies.\n";
        return;
    }

    books[index].title = newTitle;
    books[index].author = newAuthor;
    books[index].totalCopies = newTotal;
    books[index].availableCopies = newTotal - borrowed;

    saveData();

    cout << "Book updated successfully.\n";
}


// Delete book
void deleteBook() {

    string id;

    cout << "Enter Book ID to delete: ";
    getline(cin, id);

    int index = findBook(id);

    if (index == -1) {
        cout << "Book not found.\n";
        return;
    }

    for (int i = 0; i < issueCount; i++) {
        if (issues[i].bookID == id) {
            cout << "Cannot delete this book because it has issue history.\n";
            return;
        }
    }

    for (int i = index; i < bookCount - 1; i++) {
        books[i] = books[i + 1];
    }

    bookCount--;

    saveData();

    cout << "Book deleted successfully.\n";
}


// Register student
void registerStudent() {

    if (studentCount >= MAX_STUDENTS) {
        cout << "Student storage is full.\n";
        return;
    }

    Student s;

    cout << "Enter Registration Number: ";
    getline(cin, s.regNo);

    if (s.regNo == "" || findStudent(s.regNo) != -1) {
        cout << "Invalid or duplicate registration number.\n";
        return;
    }

    cout << "Enter Student Name: ";
    getline(cin, s.name);

    students[studentCount] = s;
    studentCount++;

    saveData();

    cout << "Student registered successfully.\n";
}


// Display students
void displayStudents() {

    if (studentCount == 0) {
        cout << "No students registered.\n";
        return;
    }

    cout << "\n========== STUDENT RECORDS ==========\n";

    for (int i = 0; i < studentCount; i++) {

        cout << "\nRegistration Number: " << students[i].regNo;
        cout << "\nStudent Name: " << students[i].name;
        cout << "\n-------------------------------------\n";
    }
}


// Issue book
void issueBook() {

    if (issueCount >= MAX_ISSUES) {
        cout << "Issue record storage is full.\n";
        return;
    }

    string bookID;
    string studentReg;

    cout << "Enter Book ID: ";
    getline(cin, bookID);

    int bookIndex = findBook(bookID);

    if (bookIndex == -1) {
        cout << "Book not found.\n";
        return;
    }

    if (books[bookIndex].availableCopies <= 0) {
        cout << "No copies available.\n";
        return;
    }

    cout << "Enter Student Registration Number: ";
    getline(cin, studentReg);

    int studentIndex = findStudent(studentReg);

    if (studentIndex == -1) {
        cout << "Student not registered.\n";
        return;
    }

    for (int i = 0; i < issueCount; i++) {

        if (issues[i].bookID == bookID &&
            issues[i].studentReg == studentReg &&
            issues[i].returned == false) {

            cout << "This student already has this book.\n";
            return;
        }
    }

    Issue newIssue;

    newIssue.bookID = bookID;
    newIssue.studentReg = studentReg;

    cout << "Enter Issue Date: ";
    getline(cin, newIssue.issueDate);

    cout << "Enter Due Date: ";
    getline(cin, newIssue.dueDate);

    newIssue.returned = false;

    issues[issueCount] = newIssue;
    issueCount++;

    books[bookIndex].availableCopies--;

    saveData();

    cout << "Book issued successfully.\n";
}


// Return book
void returnBook() {

    string bookID;
    string studentReg;

    cout << "Enter Book ID: ";
    getline(cin, bookID);

    cout << "Enter Student Registration Number: ";
    getline(cin, studentReg);

    for (int i = 0; i < issueCount; i++) {

        if (issues[i].bookID == bookID &&
            issues[i].studentReg == studentReg &&
            issues[i].returned == false) {

            issues[i].returned = true;

            int bookIndex = findBook(bookID);

            if (bookIndex != -1) {
                books[bookIndex].availableCopies++;
            }

            saveData();

            cout << "Book returned successfully.\n";
            return;
        }
    }

    cout << "Active issue record not found.\n";
}


// Display issued books
void displayIssuedBooks() {

    if (issueCount == 0) {
        cout << "No issue records available.\n";
        return;
    }

    cout << "\n========== ISSUE RECORDS ==========\n";

    for (int i = 0; i < issueCount; i++) {

        cout << "\nBook ID: " << issues[i].bookID;
        cout << "\nStudent Registration: " << issues[i].studentReg;
        cout << "\nIssue Date: " << issues[i].issueDate;
        cout << "\nDue Date: " << issues[i].dueDate;

        if (issues[i].returned == true) {
            cout << "\nStatus: Returned";
        }
        else {
            cout << "\nStatus: Not Returned";
        }

        cout << "\n-----------------------------------\n";
    }
}


// Main menu
void mainMenu() {

    int choice;

    do {

        cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n";

        cout << "\n1. Add Book";
        cout << "\n2. Display Books";
        cout << "\n3. Search Book";
        cout << "\n4. Update Book";
        cout << "\n5. Delete Book";

        cout << "\n6. Register Student";
        cout << "\n7. Display Students";

        cout << "\n8. Issue Book";
        cout << "\n9. Return Book";
        cout << "\n10. Display Issue Records";

        cout << "\n0. Exit";

        cout << "\n===============================================\n";

        choice = readNumber("Enter your choice: ");

        switch (choice) {

        case 1:
            addBook();
            break;

        case 2:
            displayBooks();
            break;

        case 3:
            searchBook();
            break;

        case 4:
            updateBook();
            break;

        case 5:
            deleteBook();
            break;

        case 6:
            registerStudent();
            break;

        case 7:
            displayStudents();
            break;

        case 8:
            issueBook();
            break;

        case 9:
            returnBook();
            break;

        case 10:
            displayIssuedBooks();
            break;

        case 0:
            cout << "Exiting Library Management System.\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);
}


// Main function
int main() {

    loadData();

    mainMenu();

    return 0;
}
