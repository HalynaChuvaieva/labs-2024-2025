#include <iostream>

using namespace std;

struct TreeNode {
    int value;
    TreeNode* left;
    TreeNode* right;
};


TreeNode* newNode(int value) {
    TreeNode* node = new TreeNode;
    node->value = value;
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

TreeNode* findLCA(TreeNode* root, int val1, int val2) {
    if (root == nullptr) {
        return nullptr;
    }

    if (root->value == val1 || root->value == val2) {
        return root;
    }

    TreeNode* leftLCA = findLCA(root->left, val1, val2);
    TreeNode* rightLCA = findLCA(root->right, val1, val2);

    if (leftLCA != nullptr && rightLCA != nullptr) {
        return root;
    }

    return (leftLCA != nullptr) ? leftLCA : rightLCA;
}

int main() {
    TreeNode* root = newNode(3);
    root->left = newNode(5);
    root->right = newNode(1);
    root->left->left = newNode(6);
    root->left->right = newNode(2);
    root->right->left = newNode(0);
    root->right->right = newNode(8);
    root->left->right->left = newNode(7);
    root->left->right->right = newNode(4);

    int val1 = 5, val2 = 1;
    TreeNode* lca = findLCA(root, val1, val2);
    if (lca != nullptr)
        cout << "LCA of " << val1 << " and " << val2 << " is " << lca->value << endl;

    val1 = 5, val2 = 4;
    lca = findLCA(root, val1, val2);
    if (lca != nullptr)
        cout << "LCA of " << val1 << " and " << val2 << " is " << lca->value << endl;

    return 0;
}
