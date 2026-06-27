#include <iostream>
#include <string>
using namespace std;

class Book {
public:
    int book_id;
    string title;
    string pages[3];
    int pages_count;

    Book() {
        book_id = -1;
        title = "";
        pages_count = 0;
    }
};

class User {
public:
    int user_id;
    string username;
    string password;
    string name;
    int is_admin;

    User() {
        user_id = -1;
        username = "";
        password = "";
        name = "";
        is_admin = 0;
    }
};
class Progress {
public:
    int user_id;
    int book_id;
    int currentpage;
    Progress() {
        user_id = -1;
        book_id = -1;
        currentpage = 0;
    }
};
Book books[50];
User users[50];
Progress progress[100];

int bookscount = 0;
int userscount = 0;
int progresscount = 0;
int currentuser = -1;

void loadData() {
    users[0].user_id = 1; users[0].username = "admin"; users[0].password = "123"; users[0].name = "admin"; users[0].is_admin = 1;
    users[1].user_id = 2; users[1].username = "afnan"; users[1].password = "456"; users[1].name = "Afnan"; users[1].is_admin = 0;
    userscount = 2;
    books[0].book_id = 1;
    books[0].title = "C++_Basics";
    books[0].pages[0] = "Page_1:_Welcome_to_OOP";
    books[0].pages[1] = "Page_2:_Classes_and_Objects";
    books[0].pages_count = 2;
    bookscount = 1;
}
void adminMenu() {
    int ch;
    while (true) {
        cout << "\n--- Admin Menu ---\n1. Add Book\n2. Logout\nEnter choice: ";
        cin >> ch;
        if (ch == 1) {
            string title; int n;
            cout << "Enter book title (use_underscores): ";
            cin >> title;
            cout << "How many pages (max 3)? ";
            cin >> n;
            if (n>3)
                n=3;

            books[bookscount].book_id = bookscount + 1;
            books[bookscount].title = title;
            books[bookscount].pages_count = n;
            for (int i = 0; i <n; i++) {
                cout << "Enter text for page " << i + 1 << " (use_underscores): ";
                cin >> books[bookscount].pages[i];
            }
            cout << "Done!\n";
            bookscount++;
        }
        else if (ch == 2) {
            break;
        }
    }
}

void readbook(int book) {
    int pos=-1;
  for ( int i = 0; i < progresscount; i++) {
        if (progress[i].user_id == users[currentuser].user_id && progress[i].book_id == books[book].book_id) {
            pos=i;
            break;
        }
    }
    if (pos== -1) {
        progress[progresscount].user_id = users[currentuser].user_id;
        progress[progresscount].book_id = books[book].book_id;
        progress[progresscount].currentpage = 0;
        pos= progresscount;
        progresscount++;
    }
    int ch;
    while (true) {
        int page = progress[pos].currentpage;
        cout << "\n--- Book: " << books[book].title << " ---\n";
        cout << books[book].pages[page] << "\n";
        cout << "---------------------------------\n";
        cout << "Current Page: " << page + 1 << " / " << books[book].pages_count << "\n";
        cout << "1. Next Page\n2. Previous Page\n3. Stop Reading\nEnter choice: ";
        cin >> ch;

        if (ch == 1) {
            if (page < books[book].pages_count - 1) {
                progress[pos].currentpage++;
            } else {
                cout << "You are at the last page!\n";
            }
        }
        else if (ch == 2) {
            if (page > 0) {
                progress[pos].currentpage--;
            } else {
                cout << "You are at the first page!\n";
            }
        }
        else if (ch == 3) {
            break;
        }
    }
}
void customerMenu() {
    int ch;
    while (true) {
        cout << "\n--- Customer Menu ---\n1. View Available Books\n2. Logout\nEnter choice: ";
        cin >> ch;

        if (ch == 1) {
            if (bookscount == 0) {
                cout << "No books available.\n";
                continue;
            }
            cout << "\nAvailable Books:\n";
            for (int i = 0; i < bookscount; i++) {
                cout << i + 1 << ". " << books[i].title << "\n";
            }
            cout << "Select book number to read: ";
            int num;
            cin >> num;

            if (num > 0 && num <= bookscount) {
                readbook(num - 1);
            } else {
                cout << "Invalid selection!\n";
            }
        }
        else if (ch == 2) {
            break;
        }
    }
}
int main() {
    loadData();

    int ch;
    while (true) {
        cout << "\n* Online Book Reader *\n1. Login\n2. Exit\nEnter choice: ";
        cin >> ch;

        if (ch == 1) {
            string u, p;
            cout << "Username: "; cin >> u;
            cout << "Password: "; cin >> p;

            int found= -1;
            for (int i = 0; i < userscount; i++) {
                if (users[i].username == u && users[i].password == p) {
                    found = i;
                    break;
                }
            }

            if (found == -1) {
                cout << "Wrong Data!\n";
            } else {
                currentuser = found;
                cout << "Welcome, " << users[currentuser].name << "\n";


                if (users[currentuser].is_admin == 1) {
                    adminMenu();
                } else {
                    customerMenu();
                }

                currentuser = -1;
            }
        }
        else if (ch == 2) {
            break;
        }
    }
    return 0;
}
