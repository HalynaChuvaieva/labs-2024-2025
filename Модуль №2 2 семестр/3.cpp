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

struct StackNode {
    Node* treeNode;
    StackNode* next;
};

struct Stack {
    StackNode* top;

    void init() {
        top = NULL;
    }

    bool isEmpty() {
        return top == NULL;
    }

    void push(Node* node) {
        StackNode* newNode = new StackNode;
        newNode->treeNode = node;
        newNode->next = top;
        top = newNode;
    }

    Node* pop() {
        if (isEmpty()) return NULL;
        StackNode* temp = top;
        Node* node = temp->treeNode;
        top = top->next;
        delete temp;
        return node;
    }

    void clear() {
        while (!isEmpty()) {
            pop();
        }
    }
};

void mirror(Node* root) {
    if (root == NULL)
        return;

    Stack s;
    s.init();
    s.push(root);

    while (!s.isEmpty()) {
        Node* current = s.pop();

        Node* temp = current->left;
        current->left = current->right;
        current->right = temp;

        if (current->left)
            s.push(current->left);
        if (current->right)
            s.push(current->right);
    }

    s.clear();
}

void print(Node* root) {
    if (root == NULL)
        return;
    cout << root->value << " ";
    print(root->left);
    print(root->right);
}

int main(){
    Node* root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);
    root->right->left = createNode(6);
    root->right->right = createNode(7);

    cout << "Початкове дерево: ";
    print(root);
    cout << endl;

    mirror(root);

    cout << "Віддзеркалене дерево: ";
    print(root);
    cout << endl;

    return 0;
}