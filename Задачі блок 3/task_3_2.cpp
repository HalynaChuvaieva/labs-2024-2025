#include <iostream> 
using namespace std;

struct Node {        
    int value;        
    Node* left;       
    Node* right;      
};

Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->value = value;
    newNode->left = 0;
    newNode->right = 0;
    return newNode;
}

struct QueueNode {    
    Node* treeNode;   
    QueueNode* next; 
};

struct Queue {        
    QueueNode* front;
    QueueNode* rear;
};

void initQueue(Queue& q) { 
    q.front = q.rear = 0;
}

bool isEmpty(Queue& q) {
    return q.front == 0;
}

void enqueue(Queue& q, Node* treeNode) { 
    QueueNode* temp = new QueueNode;     
    temp->treeNode = treeNode;            
    temp->next = 0;                       
    if (q.rear == 0) {                    
        q.front = q.rear = temp;          
    }
    else {                             
        q.rear->next = temp;               
        q.rear = temp;                     
    }
}

Node* dequeue(Queue& q) {
    if (isEmpty(q)) return 0;
    QueueNode* temp = q.front;
    Node* treeNode = temp->treeNode;
    q.front = q.front->next;
    if (q.front == 0) q.rear = 0;
    delete temp;
    return treeNode;
}
void Go(Node* root) { 
    if (root == 0) return; 

    Queue q;
    initQueue(q);                   
    enqueue(q, root);                

    bool LeftToRight = true;        

    while (!isEmpty(q)) {            
        int levelSize = 0;           
        QueueNode* temp = q.front;
        while (temp != 0) {         
            levelSize++;
            temp = temp->next;
        }

        int* level = new int[levelSize]; 
        for (int i = 0; i < levelSize; i++) {
            Node* current = dequeue(q);
            int index = LeftToRight ? i : (levelSize - 1 - i);
            level[index] = current->value;

            if (current->left != 0)       
                enqueue(q, current->left); 
            if (current->right != 0)      
                enqueue(q, current->right); 
        }


        cout << "[";
        for (int i = 0; i < levelSize; i++) {
            cout << level[i];
            if (i != levelSize - 1) cout << ", "; 
        }
        cout << "] ";

        delete[] level;              
        LeftToRight = !LeftToRight;
    }
}



int main() {                  
    Node* root = createNode(1);    
    root->left = createNode(2);    
    root->right = createNode(3);
    root->left->left = createNode(4); 
    root->left->right = createNode(5); 
    root->right->right = createNode(6); 

    Go(root);  

    return 0;              
}