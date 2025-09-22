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
};

struct Queue {
    int arr[MAX_SIZE];
    int front, rear, size;

    void init() {
        front = 0;
        rear = -1;
        size = 0;
    }

    bool isEmpty() { return size == 0; }

    bool isFull() { return size == MAX_SIZE; }

    void enqueue(int value) {
        if (!isFull()) {
            rear = (rear + 1) % MAX_SIZE;
            arr[rear] = value;
            size++;
        }
    }

    int dequeue() {
        if (!isEmpty()) {
            int value = arr[front];
            front = (front + 1) % MAX_SIZE;
            size--;
            return value;
        }
        return -1;
    }
};

void reverseKElements(Queue& q, int k) {
    if (q.size < k) k = q.size;

    Stack s;
    s.init();

    for (int i = 0; i < k; i++) {
        s.push(q.dequeue());
    }

    while (!s.isEmpty()) {
        q.enqueue(s.pop());
    }

    for (int i = 0; i < q.size - k; i++) {
        q.enqueue(q.dequeue());
    }
}

int main() {
    Queue q;
    q.init();

    for (int i = 1; i <= 9; i++) {
        q.enqueue(i);
    }

    int k = 3;
    reverseKElements(q, k);

    while (!q.isEmpty()) {
        cout << q.dequeue() << " ";
    }

    return 0;
}