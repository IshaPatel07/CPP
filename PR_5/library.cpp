
#include <iostream>
using namespace std;

// Abstract Base Class
class LibraryItem {

private:
    string title;
    string author;
    string dueDate;
    bool isCheckedOut;

public:

    LibraryItem() {
        this->title = "";
        this->author = "";
        this->dueDate = "";
        this->isCheckedOut = false;
    }

    LibraryItem(string title, string author) {
        this->title = title;
        this->author = author;
        this->dueDate = "";
        this->isCheckedOut = false;
    }

    virtual ~LibraryItem() {}

    // Getters
    string getTitle() {
        return title;
    }

    string getAuthor() {
        return author;
    }

    string getDueDate() {
        return dueDate;
    }

    // Setters
    void setTitle(string newTitle) {
        title = newTitle;
    }

    void setAuthor(string newAuthor) {
        author = newAuthor;
    }

    void setDueDate(string newDueDate) {
        dueDate = newDueDate;
    }

    // Pure Virtual Functions
    virtual void checkOut() = 0;
    virtual void returnItem() = 0;
    virtual void displayDetails() const = 0;

    void displayBasicDetails() const {
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "Due Date: ";

        if (dueDate == "") {
            cout << "Not Assigned" << endl;
        }
        else {
            cout << dueDate << endl;
        }

        cout << "Status: ";

        if (isCheckedOut) {
            cout << "Checked Out" << endl;
        }
        else {
            cout << "Available" << endl;
        }
    }

    bool getStatus() {
        return isCheckedOut;
    }

    void setStatus(bool status) {
        isCheckedOut = status;
    }
};


// Derived Class 1: Book
class Book : public LibraryItem {

private:
    string ISBN;

public:

    Book(string title, string author, string ISBN)
        : LibraryItem(title, author) {

        this->ISBN = ISBN;
    }

    void checkOut() override {

        if (getStatus()) {
            throw runtime_error("Book is already checked out.");
        }

        setStatus(true);
        cout << "Book checked out successfully." << endl;
    }

    void returnItem() override {

        if (!getStatus()) {
            throw runtime_error("Book is already available.");
        }

        setStatus(false);
        setDueDate("");
        cout << "Book returned successfully." << endl;
    }

    void displayDetails() const override {

        cout << endl;
        cout << "-------- Book Details --------" << endl;

        displayBasicDetails();

        cout << "ISBN: " << ISBN << endl;

        cout << "______________________________" << endl;
    }
};


// Derived Class 2: DVD
class DVD : public LibraryItem {

private:
    int duration;

public:

    DVD(string title, string author, int duration)
        : LibraryItem(title, author) {

        this->duration = duration;
    }

    void checkOut() override {

        if (getStatus()) {
            throw runtime_error("DVD is already checked out.");
        }

        setStatus(true);
        cout << "DVD checked out successfully." << endl;
    }

    void returnItem() override {

        if (!getStatus()) {
            throw runtime_error("DVD is already available.");
        }

        setStatus(false);
        setDueDate("");
        cout << "DVD returned successfully." << endl;
    }

    void displayDetails() const override {

        cout << endl;
        cout << "-------- DVD Details --------" << endl;

        displayBasicDetails();

        cout << "Duration: " << duration << " Minutes" << endl;

        cout << "______________________________" << endl;
    }
};


// Derived Class 3: Magazine
class Magazine : public LibraryItem {

private:
    int issueNumber;

public:

    Magazine(string title, string author, int issueNumber)
        : LibraryItem(title, author) {

        this->issueNumber = issueNumber;
    }

    void checkOut() override {

        if (getStatus()) {
            throw runtime_error("Magazine is already checked out.");
        }

        setStatus(true);
        cout << "Magazine checked out successfully." << endl;
    }

    void returnItem() override {

        if (!getStatus()) {
            throw runtime_error("Magazine is already available.");
        }

        setStatus(false);
        setDueDate("");
        cout << "Magazine returned successfully." << endl;
    }

    void displayDetails() const override {

        cout << endl;
        cout << "-------- Magazine Details --------" << endl;

        displayBasicDetails();

        cout << "Issue Number: " << issueNumber << endl;

        cout << "______________________________" << endl;
    }
};


// Library Management System Class
class LibrarySystem {

private:

    static const int MAX_ITEMS = 100;

    LibraryItem* libraryItems[MAX_ITEMS];

    int totalItems;

    // Search Item by Title
    LibraryItem* findItem(string title) {

        for (int i = 0; i < totalItems; i++) {

            if (libraryItems[i]->getTitle() == title) {
                return libraryItems[i];
            }
        }

        return nullptr;
    }

    // ISBN Validation
    bool checkISBN(string ISBN) {

        if (ISBN.length() != 10 && ISBN.length() != 13) {
            return false;
        }

        for (int i = 0; i < ISBN.length(); i++) {

            if (ISBN[i] < '0' || ISBN[i] > '9') {
                return false;
            }
        }

        return true;
    }

public:

    LibrarySystem() {

        totalItems = 0;

        for (int i = 0; i < MAX_ITEMS; i++) {
            libraryItems[i] = nullptr;
        }
    }

    // Destructor
    ~LibrarySystem() {

        for (int i = 0; i < totalItems; i++) {
            delete libraryItems[i];
        }
    }


    // Add Library Item
    void addItem() {

        try {

            if (totalItems >= MAX_ITEMS) {
                throw runtime_error("Library is full.");
            }

            int choice;

            string title;
            string author;

            cout << endl;
            cout << "1. Add Book" << endl;
            cout << "2. Add DVD" << endl;
            cout << "3. Add Magazine" << endl;

            cout << "Enter item type: ";
            cin >> choice;

            cout << "Enter Title: ";
            cin >> title;

            cout << "Enter Author: ";
            cin >> author;

            switch (choice) {

                case 1: {

                    string ISBN;

                    cout << "Enter ISBN: ";
                    cin >> ISBN;

                    if (!checkISBN(ISBN)) {
                        throw invalid_argument("Invalid ISBN format.");
                    }

                    libraryItems[totalItems] =
                        new Book(title, author, ISBN);

                    break;
                }

                case 2: {

                    int duration;

                    cout << "Enter DVD Duration (Minutes): ";
                    cin >> duration;

                    if (duration <= 0) {
                        throw invalid_argument("Invalid DVD duration.");
                    }

                    libraryItems[totalItems] =
                        new DVD(title, author, duration);

                    break;
                }

                case 3: {

                    int issueNumber;

                    cout << "Enter Issue Number: ";
                    cin >> issueNumber;

                    if (issueNumber <= 0) {
                        throw invalid_argument("Invalid issue number.");
                    }

                    libraryItems[totalItems] =
                        new Magazine(title, author, issueNumber);

                    break;
                }

                default:

                    cout << "Invalid item type." << endl;
                    return;
            }

            totalItems++;

            cout << "Item added successfully!" << endl;

        }
        catch (const exception& e) {

            cout << "Error: " << e.what() << endl;
        }
    }


    // Display All Items
    void displayAllItems() {

        if (totalItems == 0) {
            cout << "No items available in library." << endl;
            return;
        }

        for (int i = 0; i < totalItems; i++) {

            libraryItems[i]->displayDetails();
        }
    }


    // Search Item
    void searchItem(string title) {

        LibraryItem* item = findItem(title);

        if (item != nullptr) {

            item->displayDetails();
        }
        else {

            cout << "Item not found." << endl;
        }
    }


    // Check Out Item
    void checkOutItem(string title, string dueDate) {

        try {

            LibraryItem* item = findItem(title);

            if (item == nullptr) {
                throw runtime_error("Item not found.");
            }

            item->checkOut();

            item->setDueDate(dueDate);
        }
        catch (const exception& e) {

            cout << "Error: " << e.what() << endl;
        }
    }


    // Return Item
    void returnLibraryItem(string title) {

        try {

            LibraryItem* item = findItem(title);

            if (item == nullptr) {
                throw runtime_error("Item not found.");
            }

            item->returnItem();
        }
        catch (const exception& e) {

            cout << "Error: " << e.what() << endl;
        }
    }

};


// Main Function
int main() {

    LibrarySystem System;

    bool isOn = true;

    do {

        int choice;

        cout << endl;
        cout << "========== LIBRARY MANAGEMENT SYSTEM ==========" << endl;

        cout << "1. Add Library Item" << endl;
        cout << "2. Display All Items" << endl;
        cout << "3. Search Item" << endl;
        cout << "4. Check Out Item" << endl;
        cout << "5. Return Item" << endl;
        cout << "6. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:

                System.addItem();
                break;

            case 2:

                System.displayAllItems();
                break;

            case 3: {

                string title;

                cout << "Enter Item Title: ";
                cin >> title;

                System.searchItem(title);
                break;
            }

            case 4: {

                string title;
                string dueDate;

                cout << "Enter Item Title: ";
                cin >> title;

                cout << "Enter Due Date: ";
                cin >> dueDate;

                System.checkOutItem(title, dueDate);
                break;
            }

            case 5: {

                string title;

                cout << "Enter Item Title: ";
                cin >> title;

                System.returnLibraryItem(title);
                break;
            }

            case 6:

                isOn = false;

                cout << "Thank you for using Library Management System!" << endl;

                break;

            default:

                cout << "Invalid choice. Please try again." << endl;
        }

    } while (isOn);

    return 0;
}
