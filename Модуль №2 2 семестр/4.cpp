#include <iostream>
using namespace std;
struct Node {
    int value;
    Node* left;
    Node* right;
};
Node* createNode(int val) {
    Node* node = new Node;
    node->value = val;
    node->left = node->right = NULL;
    return node;
}

struct QueueNode {
    Node* treeNode;
    QueueNode* next;
};
struct Queue {
    QueueNode* front;
    QueueNode* rear;

    void init() {
        front = rear = NULL;
    }

    bool isEmpty() {
        return front == NULL;
    }

    void enqueue(Node* node) {
        QueueNode* newNode = new QueueNode;
        newNode->treeNode = node;
        newNode->next = NULL;
        if (rear == NULL) {
            front = rear = newNode;
        }
        else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    Node* dequeue() {
        if (isEmpty()) return NULL;
        QueueNode* temp = front;
        Node* node = temp->treeNode;
        front = front->next;
        if (front == NULL) rear = NULL;
        delete temp;
        return node;
    }

    int size() {
        int count = 0;
        QueueNode* curr = front;
        while (curr != NULL) {
            count++;
            curr = curr->next;
        }
        return count;
    }

    void clear() {
        while (!isEmpty()) dequeue();
    }
};



struct ListNode {
    int value;
    ListNode* next;
};
struct List {
    ListNode* head;

    void init() {
        head = NULL;
    }

    void push_front(int val) {
        ListNode* newNode = new ListNode;
        newNode->value = val;
        newNode->next = head;
        head = newNode;
    }

    void push_back(int val) {
        ListNode* newNode = new ListNode;
        newNode->value = val;
        newNode->next = NULL;
        if (head == NULL) {
            head = newNode;
            return;
        }
        ListNode* curr = head;
        while (curr->next != NULL) curr = curr->next;
        curr->next = newNode;
    }
    void sortDescending(){
        if (!head || !head->next) return;

        ListNode* sorted = NULL;

        while (head != NULL) {
            ListNode* current = head;
            head = head->next;

            if (sorted == NULL || current->value > sorted->value) {
                current->next = sorted;
                sorted = current;
            }
            else {
                ListNode* s = sorted;
                while (s->next != NULL && s->next->value >= current->value)
                    s = s->next;
                current->next = s->next;
                s->next = current;
            }
        }

        head = sorted;
    }

    void print() {
        ListNode* curr = head;
        while (curr != NULL) {
            cout << curr->value << " ";
            curr = curr->next;
        }
    }

    void clear() {
        while (head != NULL) {
            ListNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};



struct LevelNode {
    List levelList;
    LevelNode* next;
};
struct LevelsList {
    LevelNode* head;

    void init() {
        head = NULL;
    }

    void push_back(List& levelList) {
        LevelNode* newNode = new LevelNode;
        newNode->levelList = levelList;
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
        }
        else {
            LevelNode* curr = head;
            while (curr->next != NULL) curr = curr->next;
            curr->next = newNode;
        }
    }

    void print() {
        LevelNode* curr = head;
        int lvl = 0;
        while (curr != NULL) {
            cout << "Π³βενό " << lvl << ": ";
            curr->levelList.print();
            cout << endl;
            curr = curr->next;
            lvl++;
        }
    }

    void clear() {
        while (head != NULL) {
            LevelNode* temp = head;
            head = head->next;
            temp->levelList.clear();
            delete temp;
        }
    }
};

void getLevelsDescending(Node* root, LevelsList& levels) {
    levels.init();

    if (root == NULL)
        return;

    Queue q;
    q.init();
    q.enqueue(root);

    while (!q.isEmpty()) {
        int sz = q.size();

        List currentLevel;
        currentLevel.init();

        for (int i = 0; i < sz; i++) {
            Node* currNode = q.dequeue();
            currentLevel.push_back(currNode->value);

            if (currNode->left) q.enqueue(currNode->left);
            if (currNode->right) q.enqueue(currNode->right);
        }
        currentLevel.sortDescending();

        levels.push_back(currentLevel);
    }

    q.clear();
}

int main() {
    Node* root = createNode(8);
    root->left = createNode(3);
    root->right = createNode(10);
    root->left->left = createNode(1);
    root->left->right = createNode(6);
    root->left->right->left = createNode(4);
    root->left->right->right = createNode(7);
    root->right->right = createNode(14);
    root->right->right->left = createNode(13);


    LevelsList levels;
    getLevelsDescending(root, levels);

    levels.print();

    levels.clear();

    return 0;
}
