// AI-Based Job Recruitment Platform
#include <iostream>
#include <queue>
using namespace std;

struct Candidate {
    int id, score;
    string name;
    Candidate *left, *right;
    Candidate(int i, string n, int s) : id(i), score(s), name(n), left(NULL), right(NULL) {}
};

Candidate* insert(Candidate* root, int id, string name, int score) {
    if (!root) return new Candidate(id, name, score);
    if (id < root->id) root->left = insert(root->left, id, name, score);
    else if (id > root->id) root->right = insert(root->right, id, name, score);
    return root;
}
void inorder(Candidate* r) {
    if (!r) return;
    inorder(r->left); cout << r->id << " " << r->name << " Score:" << r->score << endl; inorder(r->right);
}
void preorder(Candidate* r) {
    if (!r) return;
    cout << r->id << " " << r->name << endl; preorder(r->left); preorder(r->right);
}
void postorder(Candidate* r) {
    if (!r) return;
    postorder(r->left); postorder(r->right); cout << r->id << " " << r->name << endl;
}
int main() {
    Candidate* root = NULL;
    root = insert(root, 103, "Riya", 88);
    root = insert(root, 101, "Aman", 75);
    root = insert(root, 105, "Kabir", 95);
    root = insert(root, 102, "Neha", 91);

    cout << "Candidates (Inorder by ID):\n"; inorder(root);
    cout << "\nPreorder Report:\n"; preorder(root);
    cout << "\nPostorder Report:\n"; postorder(root);

    priority_queue<pair<int,string>> ranking;
    ranking.push({88, "Riya"});
    ranking.push({75, "Aman"});
    ranking.push({95, "Kabir"});
    ranking.push({91, "Neha"});

    cout << "\nCandidates ranked by score:\n";
    while (!ranking.empty()) {
        cout << ranking.top().second << " - " << ranking.top().first << endl;
        ranking.pop();
    }
    return 0;
}
