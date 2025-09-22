#include <iostream>
using namespace std;

struct node{
	node* left;
	node* right;
	float value;
	char variable;
	char sign;
	node* exprassion;
};

node* createNode(float value, char variable, char sign){
	
	node* temp = new node;
	temp->value = value;
	temp->variable = variable;
	temp->sign = sign;
	
	temp->left = NULL;
	temp->right = NULL;
	temp->exprassion = NULL;
	
}

void createTree(node** root){
	
	(*root)->left = createNode(0, '_', '*');
	(*root)->left->left = createNode(3, '_', '_');
	(*root)->left->right = createNode(0, '_', '-');
	(*root)->left->right->left = createNode(5, '_', '_');
	(*root)->left->right->right = createNode(0, 'x', '_');
	(*root)->right = createNode(0, 'y', '_');
}

float operation(char sign, float x, float y){
	
	switch (sign)
	{
	case '+':
		return x+y;
		break;
	case '-':
		return x-y;
		break;
	case '*':
		return x*y;
		break;
	case '/':
		return x/y;
		break;
	default:
		cout << "how did you get here?!";
		break;
    }
	
	
}

struct varList{
	varList* left;
	varList* right;
	float value;
	char name;
};

void addVar(varList** head, varList** tail, char name){
	
	varList* check = *head;
	
	while (check)
	{
		if (check->name == name)
			return;
		check = check->right;	
	}
	
	varList* temp = new varList; 
	temp->name = name;
	
	if(!(*head)){            
		*head = temp;
		(*tail) = temp;
		temp->left = temp->right = NULL; 
		return;
	}
	
	(*tail)->right = temp; 
	temp->left = (*tail);
	temp->right = NULL;
	*tail = temp;
}

void showTree(node* nd, varList** head, varList** tail, string* str){  
	if (!nd)
		return;
	
	showTree(nd->left, head, tail);
	
	if (nd->sign != '_')
	{
		if (nd->right != NULL && nd->left != NULL)
		{
			*str += nd->sign;
		}
		else {
			cout << "the sign is in incorrect position" << endl;
		}
		
	}
	else
	
		if (nd->variable != '_')
		{
			if (nd->right == NULL && nd->left == NULL)
			{
				addVar(head, tail, nd->variable);
				*str += nd->variable;
			}
			else {
				cout << "the varuable is in incorrect position" << endl;
			}
		}	
	else
		if (nd->exprassion != NULL)
				{
				cout << endl<<"Inner tree detected!!" << endl;
				nd->value = evaluateTree(nd->exprassion);
				cout << "Inner tree finished!!" << endl;
			
				cout << "value = " << nd->value<< endl;

				*str += nd->value + 48;
				}	
	else
		*str += nd->value + 48;
			
			
	showTree(nd->right, head, tail);
	
	cout << str << endl;
	
}


float calculateExpression(node* nd, varList* head, varList* tail){
	
	if (!nd) return 0;
	
	if (nd->sign != '_')
	{
		float result;
		result = operation(nd->sign, calculateExpression(nd->left, head, tail), 
									 calculateExpression(nd->right, head, tail));
		return result;
	}
	
	if (nd->variable != '_')
	{
		varList* temp = head;
		
		while (temp and temp->name != nd->variable)
			temp = temp->right;
		return temp->value;
	}	
	
	return nd->value;
}

void getVar(varList* head, varList* tail){
	
	varList* temp = head;
	
	while (temp)
	{
		cout << "enter variable: " << temp->name  << ": ";
 		cin >> temp->value;
 		temp = temp->right;
	}
}

float evaluateTree(node* root){
	varList* head = NULL;
	varList* tail = NULL;
	
	showTree(root, &head, &tail);
	cout << endl;
	
	getVar(head, tail);
	
	float result;
	result = calculateExpression(root, head, tail);
	
	return result;
	
}

void lab(){
	
	node* root = createNode(0,'_', '+');
	createTree(&root);
	
	node* root2 = createNode(0,'_', '+');
	createTree(&root2);
		
	root->right->variable = '_';
	root->right->exprassion = root2;
	
	node* root3 = createNode(0, '_', '+');
	root3->left = createNode(1, '_', '_');
	root3->right = createNode(2, '_', '_');
	
	root2->right->exprassion = root3;
	root2->right->variable = '_';
	
	cout << evaluateTree(root);	 
	
}

int main(){
	
	lab();
	
	return 0;
}
