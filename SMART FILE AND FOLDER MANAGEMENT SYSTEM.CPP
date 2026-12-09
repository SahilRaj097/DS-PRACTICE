// Smart File and Folder Management System
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Folder {
    string name;
    vector<Folder> children;
    vector<string> files;
};

struct FileNode {
    int id;
    string name;
    FileNode *left, *right;
    FileNode(int i, string n) : id(i), name(n), left(NULL), right(NULL) {}
};

FileNode* insert(FileNode* root, int id, string name) {
    if (!root) return new FileNode(id, name);
    if (id < root->id) root->left = insert(root->left, id, name);
    else if (id > root->id) root->right = insert(root->right, id, name);
    return root;
}
void inorder(FileNode* r) {
    if (!r) return;
    inorder(r->left); cout << r->id << " " << r->name << endl; inorder(r->right);
}
void preorder(FileNode* r) {
    if (!r) return;
    cout << r->id << " " << r->name << endl; preorder(r->left); preorder(r->right);
}
void postorder(FileNode* r) {
    if (!r) return;
    postorder(r->left); postorder(r->right); cout << r->id << " " << r->name << endl;
}
int main() {
    Folder root{"Root", {}, {"readme.txt"}};
    root.children.push_back({"Documents", {}, {"notes.docx", "report.pdf"}});
    root.children.push_back({"Pictures", {}, {"photo.jpg"}});

    cout << "Folder Structure (Preorder):\n";
    cout << root.name << endl;
    for (const auto &f : root.children) {
        cout << "  " << f.name << endl;
        for (const auto &file : f.files) cout << "    " << file << endl;
    }

    FileNode* tree = NULL; // BST of files, sorted by file ID
    tree = insert(tree, 30, "report.pdf");
    tree = insert(tree, 20, "notes.docx");
    tree = insert(tree, 40, "photo.jpg");
    tree = insert(tree, 10, "readme.txt");

    cout << "\nBST Inorder (sorted by ID):\n"; inorder(tree);
    cout << "\nBST Preorder:\n"; preorder(tree);
    cout << "\nBST Postorder:\n"; postorder(tree);

    priority_queue<pair<int,string>> urgent;
    urgent.push({5, "Backup files"});
    urgent.push({10, "Restore server"});
    urgent.push({3, "Delete temporary files"});
    cout << "\nTask priority (highest first):\n";
    while (!urgent.empty()) {
        cout << urgent.top().second << " (priority " << urgent.top().first << ")\n";
        urgent.pop();
    }
    return 0;
}
