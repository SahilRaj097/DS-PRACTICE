
#include <iostream>
using namespace std;

struct Book {
    int id;
    Book *left, *right;
};

Book* insert(Book* root, int id) {
    if (root == NULL) {
        Book* n = new Book;
        n->id = id;
        n->left = n->right = NULL;
        return n;
    }

    if (id < root->id)
        root->left = insert(root->left, id);
    else if (id > root->id)
        root->right = insert(root->right, id);

    return root;
}

void display(Book* root) {
    if (root != NULL) {
        display(root->left);
        cout << root->id << " ";
        display(root->right);
    }
}

void search(Book* root, int id) {
    if (root == NULL) {
        cout << "Book not found";
        return;
    }

    if (root->id == id)
        cout << "Book found!";
    else if (id < root->id)
        search(root->left, id);
    else
        search(root->right, id);
}

int main() {
    Book* root = NULL;
    int choice, id;

    do {
        cout << "\n1.Add Book\n2.Display Books";
        cout << "\n3.Search Book\n0.Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter Book ID: ";
            cin >> id;
            root = insert(root, id);
        }
        else if (choice == 2) {
            cout << "Book IDs: ";
            display(root);
        }
        else if (choice == 3) {
            cout << "Enter Book ID: ";
            cin >> id;
            search(root, id);
        }

    } while (choice != 0);

    return 0;
}
