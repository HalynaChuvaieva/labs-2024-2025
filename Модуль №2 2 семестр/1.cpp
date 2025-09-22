#include <iostream>
using namespace std;

struct Node {
    int value;
    Node* left;
    Node* right;
};

struct LevelNode {
    int count;
    int level;
    LevelNode* next;
};

Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->value = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

int Depth(Node* root) {
    if (root == NULL)
        return 0;

    int leftDepth = Depth(root->left);
    int rightDepth = Depth(root->right);

    return (leftDepth > rightDepth ? leftDepth : rightDepth) + 1;
}

void incrementLevel(LevelNode*& head, int level) {
    LevelNode* current = head;
    LevelNode* prev = NULL;

    while (current != NULL && current->level < level) {
        prev = current;
        current = current->next;
    }

    if (current != NULL && current->level == level) {
        current->count++;
    }
    else {
        LevelNode* newNode = new LevelNode;
        newNode->level = level;
        newNode->count = 1;
        newNode->next = current;

        if (prev == NULL) {
            head = newNode;
        }
        else {
            prev->next = newNode;
        }
    }
}

void countLevels(Node* root, int level, LevelNode*& head) {
    if (root == NULL)
        return;

    incrementLevel(head, level);
    countLevels(root->left, level + 1, head);
    countLevels(root->right, level + 1, head);
}

int Width(Node* root) {
    LevelNode* head = NULL;
    countLevels(root, 0, head);

    int maxWidth = 0;
    LevelNode* current = head;
    while (current != NULL) {
        if (current->count > maxWidth)
            maxWidth = current->count;
        current = current->next;
    }

    while (head != NULL) {
        LevelNode* temp = head;
        head = head->next;
        delete temp;
    }

    return maxWidth;
}
int main() {
    Node* root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);
    root->right->right = createNode(6);

    int depth = Depth(root);
    int width = Width(root);

    cout << "Глибина дерева: " << depth << endl;
    cout << "Ширина дерева: " << width << endl;

    return 0;
}