
#include <iostream>
#include <string>
using namespace std;

struct Book {
    int id;
    string title, category;
    Book *left, *right;
};

Book* createBook(int id, string title, string category) {
    Book* node = new Book;
    node->id = id;
    node->title = title;
    node->category = category;
    node->left = node->right = NULL;
    return node;
}

Book* insert(Book* root, int id, string title, string category) {
    if (root == NULL)
        return createBook(id, title, category);

    if (id < root->id)
        root->left = insert(root->left, id, title, category);
    else if (id > root->id)
        root->right = insert(root->right, id, title, category);
    else
        cout << "Book ID already exists!\n";

    return root;
}

Book* search(Book* root, int id) {
    if (root == NULL || root->id == id)
        return root;

    if (id < root->id)
        return search(root->left, id);

    return search(root->right, id);
}

Book* findMin(Book* root) {
    while (root && root->left != NULL)
        root = root->left;
    return root;
}

Book* deleteBook(Book* root, int id) {
    if (root == NULL) return root;

    if (id < root->id)
        root->left = deleteBook(root->left, id);
    else if (id > root->id)
        root->right = deleteBook(root->right, id);
    else {
        if (root->left == NULL) {
            Book* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL) {
            Book* temp = root->left;
            delete root;
            return temp;
        }

        Book* temp = findMin(root->right);
        root->id = temp->id;
        root->title = temp->title;
        root->category = temp->category;
        root->right = deleteBook(root->right, temp->id);
    }
    return root;
}

void inorder(Book* root) {
    if (root) {
        inorder(root->left);
        cout << root->id << "  " << root->title
             << "  " << root->category << endl;
        inorder(root->right);
    }
}

void preorder(Book* root) {
    if (root) {
        cout << root->id << "  " << root->title << endl;
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(Book* root) {
    if (root) {
        postorder(root->left);
        postorder(root->right);
        cout << root->id << "  " << root->title << endl;
    }
}

void categorySearch(Book* root, string cat) {
    if (root) {
        categorySearch(root->left, cat);
        if (root->category == cat)
            cout << root->id << " " << root->title << endl;
        categorySearch(root->right, cat);
    }
}

int countBooks(Book* root) {
    if (root == NULL) return 0;
    return 1 + countBooks(root->left) + countBooks(root->right);
}

int main() {
    Book* root = NULL;
    int choice, id;
    string title, category;

    do {
        cout << "\n--- SMART LIBRARY SYSTEM ---";
        cout << "\n1. Add Book";
        cout << "\n2. Delete Book";
        cout << "\n3. Search Book";
        cout << "\n4. Display Books (Inorder)";
        cout << "\n5. Preorder Traversal";
        cout << "\n6. Postorder Traversal";
        cout << "\n7. Search by Category";
        cout << "\n8. Book Report";
        cout << "\n0. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter Book ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Book Title: ";
            getline(cin, title);
            cout << "Enter Category: ";
            getline(cin, category);
            root = insert(root, id, title, category);
            break;

        case 2:
            cout << "Enter Book ID to delete: ";
            cin >> id;
            root = deleteBook(root, id);
            cout << "Delete operation completed.\n";
            break;

        case 3:
            cout << "Enter Book ID: ";
            cin >> id;
            {
                Book* b = search(root, id);
                if (b)
                    cout << b->title << " - " << b->category << endl;
                else
                    cout << "Book not found!\n";
            }
            break;

        case 4:
            cout << "ID  TITLE  CATEGORY\n";
            inorder(root);
            break;

        case 5:
            preorder(root);
            break;

        case 6:
            postorder(root);
            break;

        case 7:
            cin.ignore();
            cout << "Enter Category: ";
            getline(cin, category);
            categorySearch(root, category);
            break;

        case 8:
            cout << "Total Books: " << countBooks(root) << endl;
            cout << "Library Report:\n";
            inorder(root);
            break;

        case 0:
            cout << "Exiting Library System.\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
