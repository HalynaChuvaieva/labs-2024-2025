#include <iostream>
#include <cstring>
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

string decodeString(string s) {
    Stack charStack, numStack;
    charStack.init();
    numStack.init();

    string result = "";
    string temp;

    for (int i = 0; i < s.length(); i++) {
        if (isdigit(s[i])) {
            int num = 0;
            while (isdigit(s[i])) {
                num = num * 10 + (s[i] - '0');
                i++;
            }
            numStack.push(num);
            i--;
        }
        else if (s[i] == '[') {
            charStack.push(s[i]);
        }
        else if (s[i] == ']') {
            temp = "";
            while (charStack.peek() != '[') {
                temp = charStack.pop() + temp;
            }
            charStack.pop();

            int repeat = numStack.pop();
            string expanded = "";
            for (int j = 0; j < repeat; j++) {
                expanded += temp;
            }

            for (char c : expanded) {
                charStack.push(c);
            }
        }
        else {
            charStack.push(s[i]);
        }
    }

    while (!charStack.isEmpty()) {
        result = charStack.pop() + result;
    }

    return result;
}

int main() {
    string input = "2[ab3[c]]";
    cout << decodeString(input) << endl;
    return 0;
}