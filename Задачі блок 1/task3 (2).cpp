#include <iostream>

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

struct StackNode {
    int data;
    StackNode* next;
    StackNode(int val) : data(val), next(nullptr) {}
};

void push(StackNode*& top, int val) {
    StackNode* newNode = new StackNode(val);
    newNode->next = top;
    top = newNode;
}

int pop(StackNode*& top) {
    if (!top) throw std::underflow_error("Stack is empty");
    int val = top->data;
    StackNode* temp = top;
    top = top->next;
    delete temp;
    return val;
}

bool isEmpty(StackNode* top) {
    return top == nullptr;
}

void clearStack(StackNode*& top) {
    while (!isEmpty(top)) pop(top);
}

bool isPalindrome(Node* head) {
    if (!head || !head->next) return true;

    StackNode* stack = nullptr;
    Node* slow = head;
    Node* fast = head;

    while (fast && fast->next) {
        push(stack, slow->data);
        slow = slow->next;
        fast = fast->next->next;
    }

    if (fast) slow = slow->next;

    while (slow) {
        if (pop(stack) != slow->data) {
            clearStack(stack);
            return false;
        }
        slow = slow->next;
    }

    clearStack(stack);
    return true;
}

void append(Node*& head, int val) {
    if (!head) {
        head = new Node(val);
        return;
    }
    Node* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = new Node(val);
}

void deleteList(Node*& head) {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    Node* head = nullptr;
    append(head, 1);
    append(head, 2);
    append(head, 3);
    append(head, 2);
    append(head, 1);

    std::cout << (isPalindrome(head) ? "Palindrome" : "Not a palindrome") << std::endl;

    deleteList(head);
    return 0;
}
