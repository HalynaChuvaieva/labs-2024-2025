#include <iostream>
using namespace std;

const int MAX_SIZE = 1000;

struct Stack {
    int arr[MAX_SIZE];
    int top;

    void init() {
        top = -1;
    }

    bool isEmpty() {
        return (top == -1);
    }

    bool isFull() {
        return (top == MAX_SIZE - 1);
    }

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

struct Queue {
    Stack s1, s2;

    void init() {
        s1.init();
        s2.init();
    }

    bool isEmpty() {
        return s1.isEmpty() && s2.isEmpty();
    }

    void push(int value) {
        s1.push(value);
    }

    int pop() {
        if (s2.isEmpty()) {
            while (!s1.isEmpty()) {
                s2.push(s1.pop());
            }
        }
        if (s2.isEmpty()) {
            return -1; 
        }

        return s2.pop();
    }
};

int main() {
    setlocale(LC_CTYPE, "ukr");
    Queue q;
    q.init();
    q.push(1);
    q.push(2);
    q.push(3);
    q.push(4);
    q.push(5);
    cout << "Видалили: " << q.pop() << endl; 
    cout << "Видалили: " << q.pop() << endl; 

    q.push(6);
    q.push(7);

    while (!q.isEmpty()) {
        cout << "Видалили: " << q.pop() << endl;
    }

    return 0;
}