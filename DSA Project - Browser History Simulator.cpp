#include <iostream>
#include <string>
using namespace std;

// Doubly linked list node
struct Node {
    string title;
    string url;
    Node *prev;    
    Node *next;     
};

Node *head = NULL;      
Node *tail = NULL;      
Node *current = NULL;   

//Stack
const int MAX = 100;

struct Stack {
    Node *items[MAX];
    int top;            
};

Stack backStack;
Stack forwardStack;

void initStack(Stack &s) {
    s.top = -1;
}

bool isEmpty(Stack &s) {
    return s.top == -1;
}

bool isFull(Stack &s) {
    return s.top == MAX - 1;
}

void push(Stack &s, Node *n) {
    if (isFull(s)) {
        cout << "Stack is full.\n";
        return;
    }
    s.top++;
    s.items[s.top] = n;
}

Node *pop(Stack &s) {
    if (isEmpty(s)) return NULL;
    Node *n = s.items[s.top];
    s.top--;
    return n;
}

Node *peek(Stack &s) {
    if (isEmpty(s)) return NULL;
    return s.items[s.top];
}

// ---------- Visit Website ----------
void visitWebsite() {
    Node *n = new Node;
    cout << "Enter website title: ";
    getline(cin, n->title);
    cout << "Enter website URL: ";
    getline(cin, n->url);
    n->prev = NULL;
    n->next = NULL;

    // insert the new website at the end of the list
    if (head == NULL) {
        head = n;
        tail = n;
    } else {
        tail->next = n;
        n->prev = tail;
        tail = n;
    }

    if (current != NULL)
        push(backStack, current);   // save old page in back stack
    initStack(forwardStack);        // visiting a new page clears forward history
    current = n;
    cout << "Current Page: " << current->title << endl;
}

// ---------- Go Back ----------
void goBack() {
    if (isEmpty(backStack)) {
        cout << "No previous page.\n";
        return;
    }
    push(forwardStack, current);    // current page goes to forward stack
    current = pop(backStack);       // previous page becomes current
    cout << "Going Back...\n";
    cout << "Current Page: " << current->title << endl;
}

// ---------- Go Forward ----------
void goForward() {
    if (isEmpty(forwardStack)) {
        cout << "No page to go forward to.\n";
        return;
    }
    push(backStack, current);       // current page goes to back stack
    current = pop(forwardStack);    // next page becomes current
    cout << "Going Forward...\n";
    cout << "Current Page: " << current->title << endl;
}

// ---------- View History ----------
void displayHistory() {
    if (head == NULL) {
        cout << "History is empty.\n";
        return;
    }
    cout << "\n========== BROWSING HISTORY ==========\n";
    int i = 1;
    Node *temp = head;
    while (temp != NULL) {
        cout << i << ". " << temp->title << endl;
        cout << "   URL: " << temp->url << endl << endl;
        temp = temp->next;
        i++;
    }
    cout << "======================================\n";
}

// Search History (Linear Search)
void searchHistory() {
    string key;
    cout << "Enter title or URL to search: ";
    getline(cin, key);

    Node *temp = head;
    while (temp != NULL) {          // check every node one by one
        if (temp->title == key || temp->url == key) {
            cout << "Website found!\n";
            cout << "Title: " << temp->title << endl;
            cout << "URL: " << temp->url << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "No matching website found.\n";
}

// ---------- Sort History (Bubble Sort by title) ----------
void sortHistory() {
    if (head == NULL || head->next == NULL) {
        cout << "Not enough entries to sort.\n";
        return;
    }

    
    string curTitle, curUrl;
    if (current != NULL) {
        curTitle = current->title;
        curUrl = current->url;
    }

    bool swapped;
    do {
        swapped = false;
        Node *temp = head;
        while (temp->next != NULL) {
            if (temp->title > temp->next->title) {
                // swap title
                string t = temp->title;
                temp->title = temp->next->title;
                temp->next->title = t;
                // swap url
                string u = temp->url;
                temp->url = temp->next->url;
                temp->next->url = u;
                swapped = true;
            }
            temp = temp->next;
        }
    } while (swapped);              // stop early if no swaps happened

    // the order changed, so reset the stacks and find the current page again
    initStack(backStack);
    initStack(forwardStack);
    if (current != NULL) {
        Node *temp = head;
        while (temp != NULL) {
            if (temp->title == curTitle && temp->url == curUrl) {
                current = temp;
                break;
            }
            temp = temp->next;
        }
    }
    cout << "History sorted alphabetically.\n";
}

// ---------- Main ----------
int main() {
    initStack(backStack);
    initStack(forwardStack);
    int choice;

    do {
        cout << "\n************************************************";
		cout << "\n|          BROWSER HISTORY SIMULATOR           |\n";
		cout << "************************************************\n";
        cout << "|1.               Visit Website                |\n";
        cout << "|2.                  Go Back                   |\n";
        cout << "|3.                 Go Forward                 |\n";
        cout << "|4.             View Browsing History          |\n";
        cout << "|5.                Search Website              |\n";
        cout << "|6.                 Sort History               |\n";
        cout << "|7.                     Exit                   |\n";
        cout << "------------------------------------------------\n";
		cout << "Enter your choice: ";
        cin >> choice;
        if (cin.fail()) {           // user typed a letter instead of a number
            cin.clear();
            choice = 0;
        }
        cin.ignore(1000, '\n');

        if (choice == 1) visitWebsite();
        else if (choice == 2) goBack();
        else if (choice == 3) goForward();
        else if (choice == 4) displayHistory();
        else if (choice == 5) searchHistory();
        else if (choice == 6) sortHistory();
        else if (choice == 7) cout << "Goodbye<3\n";
        else cout << "Invalid choice.\n";

    } while (choice != 7);

    return 0;
}