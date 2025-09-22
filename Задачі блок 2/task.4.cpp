#include <iostream>
using namespace std;

const int MAX_SIZE = 1000;

struct Stack {
    int arr[MAX_SIZE];
    int top;

    void init() { top = -1; }

    bool isEmpty() { return top == -1; }

    bool isFull() { return top == MAX_SIZE - 1; }

    void push(int value) {
        if (!isFull()) {
            arr[++top] = value;
        }
    }

    int pop() {
        if (!isEmpty()) {
            return arr[top--];
        }
        return -1;
    }

    int peek() {
        if (!isEmpty()) {
            return arr[top];
        }
        return -1;
    }
};

bool validatePopOrder(int pushOrder[], int popOrder[], int n) {
    Stack s;
    s.init();

    int j = 0; // Індекс для popOrder

    for (int i = 0; i < n; i++) {
        s.push(pushOrder[i]);

        while (!s.isEmpty() && s.peek() == popOrder[j]) {
            s.pop();
            j++;
        }
    }

    return s.isEmpty();
}

int main() {
    int pushOrder[] = { 1, 2, 3, 4, 5 };
    int popOrder1[] = { 4, 5, 3, 2, 1 }; 
    int popOrder2[] = { 4, 3, 5, 1, 2 }; 

    int n = sizeof(pushOrder) / sizeof(pushOrder[0]);

    if (validatePopOrder(pushOrder, popOrder1, n))
        cout << "popOrder1 є можливим." << endl;
    else
        cout << "popOrder1 неможливий." << endl;

    if (validatePopOrder(pushOrder, popOrder2, n))
        cout << "popOrder2 є можливим." << endl;
    else
        cout << "popOrder2 неможливий." << endl;

    return 0;
}