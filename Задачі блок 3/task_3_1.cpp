#include <iostream>
using namespace std;

struct Node {
    Node* left;
    Node* right;
    int value;
};

struct ListNode {
    int value;
    ListNode* prev;
    ListNode* next;
};

Node* CreateNode(int a) {
    Node* nd = new Node;
    nd->value = a;
    nd->right = nullptr;
    nd->left = nullptr;
    return nd;
}

void CreateTree(Node** nd) {
    (*nd)->left = CreateNode(9);
    (*nd)->right = CreateNode(1);
    (*nd)->left->left = CreateNode(-14);
    (*nd)->left->right = CreateNode(22);
    (*nd)->right->left = CreateNode(4);
    (*nd)->right->right = CreateNode(-11);
    (*nd)->right->left->left = CreateNode(-3);
    (*nd)->right->left->right = CreateNode(15);
    (*nd)->right->right->left = CreateNode(29);
    (*nd)->right->right->right = CreateNode(17);
}

int Max(int a, int b) {
    if (a > b) {
        return a;
    }
    else {
        return b;
    }
}

ListNode* bestPathHead = nullptr;
ListNode* bestPathTail = nullptr;

ListNode* tempPathHead = nullptr;
ListNode* tempPathTail = nullptr;

void AddToTempPath(int value) {
    ListNode* newNode = new ListNode{ value, tempPathTail, nullptr };
    if (tempPathTail) tempPathTail->next = newNode;
    else tempPathHead = newNode;
    tempPathTail = newNode;
}

void RemoveLastFromTempPath() {
    if (tempPathTail) {
        ListNode* last = tempPathTail;
        tempPathTail = tempPathTail->prev;
        if (tempPathTail) tempPathTail->next = nullptr;
        else tempPathHead = nullptr;
        delete last;
    }
}

void CopyTempPath() {
    while (bestPathHead) {
        ListNode* toDelete = bestPathHead;
        bestPathHead = bestPathHead->next;
        delete toDelete;
    }
    bestPathTail = nullptr;


    for (ListNode* cur = tempPathHead; cur != nullptr; cur = cur->next) {
        ListNode* newNode = new ListNode{cur->value, bestPathTail, nullptr};
        if (bestPathTail) bestPathTail->next = newNode;
        else bestPathHead = newNode;
        bestPathTail = newNode;
    }
}

int MaxPathSum(Node* nd, int& globalMax) {
    if (nd == nullptr) return 0;

    AddToTempPath(nd->value);

    int left = MaxPathSum(nd->left, globalMax);
    int right = MaxPathSum(nd->right, globalMax);

    if (left < 0) left = 0;
    if (right < 0) right = 0;

    int currentSum = left + right + nd->value;

    if (currentSum > globalMax) {
        globalMax = currentSum;
        CopyTempPath();
    }

    RemoveLastFromTempPath();
    return nd->value + Max(left, right);
}

int FindMaxPathSum(Node* root) {
    int globalMax = -1000000;
    MaxPathSum(root, globalMax);
    return globalMax;
}

void PrintBestPath() {
    cout << "Path with max sum: ";
    for (ListNode* cur = bestPathHead; cur != nullptr; cur = cur->next) {
        cout << cur->value;
        if (cur->next) cout << " -> ";
    }
    cout << endl;
}

int main() {
    Node* root = CreateNode(-10);
    CreateTree(&root);

    int maxSum = FindMaxPathSum(root);
    cout << "Max sum: " << maxSum << endl;
    PrintBestPath();

    return 0;
}






