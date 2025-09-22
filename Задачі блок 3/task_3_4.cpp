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
};

void Right(node** root) {
	node* cur = *root;
	cout << "[" << cur->value << ", ";
	while (cur->right != NULL) {
		cout << cur->right->value << ", ";
		cur = cur->right;
	}
	cout << "]" << endl;
}

int main() {
	node* root = createNode(1);
	root->left = createNode(2);
	root->left->right = createNode(5);
	root->right = createNode(3);
	root->right->right = createNode(4);

	Right(&root);

}