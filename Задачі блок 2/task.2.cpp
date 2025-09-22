#include <iostream>
using namespace std;

const int MAX_SIZE = 1000;

struct Stack {
    char arr[MAX_SIZE];
    int top;

    void init() {
        top = -1;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == MAX_SIZE - 1;
    }

    void push(char c) {
        if (!isFull()) {
            arr[++top] = c;
        }
    }

    char pop() {
        if (!isEmpty()) {
            return arr[top--];
        }
        return '\0';
    }

    char peek() {
        if (!isEmpty()) {
            return arr[top];
        }
        return '\0';
    }
};

bool isMatchingPair(char open, char close) {
    return (open == '(' && close == ')') ||
        (open == '[' && close == ']') ||
        (open == '{' && close == '}');
}

bool isBalanced(string s) {
    Stack stack;
    stack.init();

    for (int i = 0; i < s.length(); i++) {
        char c = s[i];

        if (c == '(' ||  c == '[' ||  c == '{') {
            stack.push(c);
        }
        else if (c == ')' || c == ']' ||  c == '}') {
            if (stack.isEmpty() || !isMatchingPair(stack.pop(), c)) {
                return false;
            }
        }
    }
    return stack.isEmpty();
}

int main() {
    setlocale(LC_CTYPE, "ukr");
    string input1 = "{{()}}";
    string input2 = "{[()]";

    if (isBalanced(input1)) cout << "Рядок збалансований." << endl;
    else cout << "Рядок не збалансований." << endl;

    if (isBalanced(input2)) cout << "Рядок збалансований." << endl;
    else cout << "Рядок не збалансований." << endl;

    return 0;
}