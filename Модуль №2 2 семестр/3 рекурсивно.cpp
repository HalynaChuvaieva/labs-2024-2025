#include <iostream>
using namespace std;

struct Node {
    int value;
    Node* left;
    Node* right;
};

Node* createNode(int val) {
    Node* newNode = new Node;
    newNode->value = val;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

void mirror(Node* root) {
    if (root == NULL)
        return;

    Node* temp = root->left;
    root->left = root->right;
    root->right = temp;

    mirror(root->left);
    mirror(root->right);
}

void print(Node* root) {
    if (root == NULL)
        return;
    cout << root->value << " ";
    print(root->left);
    print(root->right);
}


int main() {
    Node* root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);
    root->right->left = createNode(6);
    root->right->right = createNode(7);

    cout << "Початкове дерево (preorder): ";
    print(root);
    cout << endl;

    mirror(root);

    cout << "Віддзеркалене дерево (preorder): ";
    print(root);
    cout << endl;

    return 0;
}
