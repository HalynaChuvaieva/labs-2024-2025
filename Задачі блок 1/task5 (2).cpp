#include <iostream>
#include <climits>

const int MAX_SIZE = 1000;

struct Stack {
    int data[MAX_SIZE];
    int minData[MAX_SIZE];
    int topIndex;
    int minTopIndex;
};

void init(Stack& s) {
    s.topIndex = -1;
    s.minTopIndex = -1;
}

void push(Stack& s, int value) {
    if (s.topIndex >= MAX_SIZE - 1) {
        std::cerr << "Stack overflow" << std::endl;
        return;
    }
    s.data[++s.topIndex] = value;
    if (s.minTopIndex == -1 || value <= s.minData[s.minTopIndex]) {
        s.minData[++s.minTopIndex] = value;
    }
}

void pop(Stack& s) {
    if (s.topIndex == -1) {
        std::cerr << "Stack underflow" << std::endl;
        return;
    }
    int value = s.data[s.topIndex--];
    if (value == s.minData[s.minTopIndex]) {
        s.minTopIndex--;
    }
}

int top(Stack& s) {
    if (s.topIndex == -1) {
        std::cerr << "Stack is empty" << std::endl;
        return INT_MIN;
    }
    return s.data[s.topIndex];
}

int getMin(Stack& s) {
    if (s.minTopIndex == -1) {
        std::cerr << "Stack is empty" << std::endl;
        return INT_MIN;
    }
    return s.minData[s.minTopIndex];
}

int main() {
    Stack s;
    init(s);
    push(s, 5);
    push(s, 2);
    push(s, 3);
    std::cout << "Min element: " << getMin(s) << std::endl;
    pop(s);
    std::cout << "Min element after pop: " << getMin(s) << std::endl;
    pop(s);
    std::cout << "Min element after another pop: " << getMin(s) << std::endl;
    return 0;
}
