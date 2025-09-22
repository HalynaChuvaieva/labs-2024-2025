#include <iostream>
using namespace std;

struct node {
    node* left;
    node* right;
    int value;
};

node* createNode(int value) {
    node* temp = new node;
    temp->value = value;
    temp->left = NULL;
    temp->right = NULL;
    return temp;
}

int binaryToDecimal(string binaryStr) {
    int num = 0;
    for (int i = 0; i < binaryStr.length(); i++) {
        num = num * 2 + (binaryStr[i] - '0');
    }
    return num;
}

int sum(node* root, string currentPath) {
    if (root == NULL) return 0;

    currentPath += (root->value == 0) ? '0' : '1';

    if (root->left == NULL && root->right == NULL) {
        return binaryToDecimal(currentPath);
    }

    return sum(root->left, currentPath) + sum(root->right, currentPath);
}

int main(){
    node* root = createNode(1);
    root->left = createNode(0);
    root->right = createNode(1);
    root->left->left = createNode(0);
    root->right->left = createNode(0);
    root->right->right = createNode(1);

    int totalSum = sum(root, "");
    cout << "Total Sum of all root-to-leaf binary numbers: " << totalSum << endl;

    return 0;
}
