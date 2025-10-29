#include <iostream>
#include <string>

using namespace std;

class BookNode {
public:
    int BookID;
    string BookTitle;
    string AuthorName;
    string Status;
    BookNode* next;

    BookNode(int id, string title, string author) {
        BookID = id;
        BookTitle = title;
        AuthorName = author;
        Status = "Available";
        next = NULL;
    }
};

class TransactionNode {
public:
    int BookID;
    string Action;
    string PreviousStatus;
    TransactionNode* next;

    TransactionNode(int id, string action, string prevStatus) {
        BookID = id;
        Action = action;
        PreviousStatus = prevStatus;
        next = NULL;
    }
};

class Library {
public:
    BookNode* BookList;
    TransactionNode* TransactionStack;

    Library() {
        BookList = NULL;
        TransactionStack = NULL;
    }

    void insertBook() {
        int id;
        string title;
        string author;

        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore(); 
        cout << "Enter Book Title: ";
        getline(cin, title);
        cout << "Enter Author Name: ";
        getline(cin, author);

        BookNode* newNode = new BookNode(id, title, author);
        newNode->next = BookList;
        BookList = newNode;
        cout << "Book added successfully." << endl;
    }

    void deleteBook(int id) {
        BookNode* temp = BookList;
        BookNode* prev = NULL;

        if (temp != NULL && temp->BookID == id) {
            BookList = temp->next;
            delete temp;
            cout << "Book deleted successfully." << endl;
            return;
        }

        while (temp != NULL && temp->BookID != id) {
            prev = temp;
            temp = temp->next;
        }

        if (temp == NULL) {
            cout << "Book ID not found." << endl;
            return;
        }

        prev->next = temp->next;
        delete temp;
        cout << "Book deleted successfully." << endl;
    }

    void searchBook(int id) {
        BookNode* temp = BookList;
        while (temp != NULL) {
            if (temp->BookID == id) {
                cout << "Book Found:" << endl;
                cout << "ID: " << temp->BookID << endl;
                cout << "Title: " << temp->BookTitle << endl;
                cout << "Author: " << temp->AuthorName << endl;
                cout << "Status: " << temp->Status << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Book ID not found." << endl;
    }

    void displayBooks() {
        BookNode* temp = BookList;
        if (temp == NULL) {
            cout << "Library is empty." << endl;
            return;
        }
        cout << "--- Library Books ---" << endl;
        while (temp != NULL) {
            cout << "ID: " << temp->BookID;
            cout << ", Title: " << temp->BookTitle;
            cout << ", Author: " << temp->AuthorName;
            cout << ", Status: " << temp->Status << endl;
            temp = temp->next;
        }
        cout << "---------------------" << endl;
    }

    BookNode* findBook(int id) {
        BookNode* temp = BookList;
        while (temp != NULL) {
            if (temp->BookID == id) {
                return temp;
            }
            temp = temp->next;
        }
        return NULL;
    }
    
    void pushTransaction(int id, string action, string prevStatus) {
        TransactionNode* newNode = new TransactionNode(id, action, prevStatus);
        newNode->next = TransactionStack;
        TransactionStack = newNode;
    }

    void issueBook(int id) {
        BookNode* book = findBook(id);
        if (book != NULL) {
            if (book->Status == "Available") {
                pushTransaction(id, "issue", book->Status);
                book->Status = "Issued";
                cout << "Book issued successfully." << endl;
            } else {
                cout << "Book is already issued." << endl;
            }
        } else {
            cout << "BookID not found." << endl;
        }
    }

    void returnBook(int id) {
        BookNode* book = findBook(id);
        if (book != NULL) {
            if (book->Status == "Issued") {
                pushTransaction(id, "return", book->Status);
                book->Status = "Available";
                cout << "Book returned successfully." << endl;
            } else {
                cout << "Book is already available." << endl;
            }
        } else {
            cout << "BookID not found." << endl;
        }
    }

    void undoTransaction() {
        if (TransactionStack == NULL) {
            cout << "No transactions to undo." << endl;
            return;
        }

        TransactionNode* top = TransactionStack;
        TransactionStack = TransactionStack->next;

        BookNode* book = findBook(top->BookID);
        if (book != NULL) {
            book->Status = top->PreviousStatus;
            cout << "Undo successful: BookID " << book->BookID;
            cout << " status reverted to " << book->Status << endl;
        } else {
            cout << "Undo failed: BookID " << top->BookID << " not found." << endl;
        }
        
        delete top;
    }

    void viewTransactions() {
        TransactionNode* temp = TransactionStack;
        if (temp == NULL) {
            cout << "No transactions in history." << endl;
            return;
        }
        cout << "--- Transaction History (Recent First) ---" << endl;
        while (temp != NULL) {
            cout << "Action: " << temp->Action;
            cout << ", BookID: " << temp->BookID;
            cout << ", (Previous Status: " << temp->PreviousStatus << ")" << endl;
            temp = temp->next;
        }
        cout << "------------------------------------------" << endl;
    }
};

int main() {
    Library system;
    int choice;
    int bookID;
    cout << "Welcome to the Vidit Inc. Powered Library Book Management System" << endl;
    cout << "----------------------------------------------" << endl;


    do {
        cout << "\nLibrary Book Management System" << endl;
        cout << "1. Insert Book" << endl;
        cout << "2. Delete Book" << endl;
        cout << "3. Search Book" << endl;
        cout << "4. Display All Books" << endl;
        cout << "5. Issue Book" << endl;
        cout << "6. Return Book" << endl;
        cout << "7. Undo Last Transaction" << endl;
        cout << "8. View Transaction History" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                system.insertBook();
                break;
            case 2:
                cout << "Enter BookID to delete: ";
                cin >> bookID;
                system.deleteBook(bookID);
                break;
            case 3:
                cout << "Enter BookID to search: ";
                cin >> bookID;
                system.searchBook(bookID);
                break;
            case 4:
                system.displayBooks();
                break;
            case 5:
                cout << "Enter BookID to issue: ";
                cin >> bookID;
                system.issueBook(bookID);
                break;
            case 6:
                cout << "Enter BookID to return: ";
                cin >> bookID;
                system.returnBook(bookID);
                break;
            case 7:
                system.undoTransaction();
                break;
            case 8:
                system.viewTransactions();
                break;
            case 0:
                cout << "Exiting system." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
        
        if (choice >= 1 && choice <= 7) {
            system.displayBooks();
        }

    } while (choice != 0);

    return 0;
}
