#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

struct Node {
    double value;
    Node* next;
    Node* prev;
};

struct Queue {
    Node* head = nullptr;

    void push(double x) {
        Node* newNode = new Node{ x, nullptr, nullptr };
        if (!head) {
            head = newNode;
            head->next = head;
            head->prev = head;
        }
        else {
            Node* tail = head->prev;
            tail->next = newNode;
            newNode->prev = tail;
            newNode->next = head;
            head->prev = newNode;
        }
    }

    void clear() {
        if (!head) return;
        Node* current = head;
        do {
            Node* tmp = current;
            current = current->next;
            delete tmp;
        } while (current != head);
        head = nullptr;
    }
};

bool hasCommonDivisor(double x, int n) {
    int a = abs((int)x);
    while (n != 0) {
        int temp = n;
        n = a % n;
        a = temp;
    }
    return a > 1; 
}

int fibonacci(int n) {
    if (n <= 1) return n;
    int a = 0, b = 1, c;
    for (int i = 2; i <= n; ++i) {
        c = a + b;
        a = b;
        b = c;
    }
    return c;
}

struct DualList {
    double* array;  
    int size;       
    int offsetA;    
    int offsetB;    
    int lengthA;    
    int lengthB;    

    void init(int totalSize, int offsetA, int offsetB) {
        this->size = totalSize;
        this->offsetA = offsetA;
        this->offsetB = offsetB;
        this->lengthA = 0;
        this->lengthB = 0;
        array = new double[totalSize];
    }

    void addToA(double value) {
        if (lengthA + lengthB >= size - offsetA - offsetB) {
            int newSize = size * 2;
            double* newArray = new double[newSize];

            for (int i = 0; i < lengthA; i++) {
                newArray[offsetA + i] = array[offsetA + i];
            }

            for (int i = 0; i < lengthB; i++) {
                newArray[size - offsetB - lengthB + i] = array[size - offsetB - lengthB + i];
            }

            delete[] array;
            array = newArray;
            size = newSize;
        }

        array[offsetA + lengthA] = value;
        lengthA++;
    }

    void addToB(double value) {
        if (lengthA + lengthB >= size - offsetA - offsetB) {
            int newSize = size * 2;
            double* newArray = new double[newSize];
            for (int i = 0; i < lengthA; i++) {
                newArray[offsetA + i] = array[offsetA + i];
            }
            for (int i = 0; i < lengthB; i++) {
                newArray[newSize - offsetB - lengthB + i] = array[size - offsetB - lengthB + i];
            }

            delete[] array;
            array = newArray;
            size = newSize;
        }

        array[size - offsetB - lengthB - 1] = value;
        lengthB++;
    }

    void printLists() {
        cout << "Підмножина A: ";
        for (int i = 0; i < lengthA; i++) {
            cout << array[offsetA + i] << " ";
        }
        cout << "\nПідмножина B: ";
        for (int i = 0; i < lengthB; i++) {
            cout << array[size - offsetB - lengthB + i] << " ";
        }
        cout << endl;
    }

    void clear() {
        delete[] array;
    }
};

int main() {
    setlocale(LC_CTYPE, "ukr");
    ifstream file("data.txt"); 
    if (!file) {
        cerr << "Не вдалося відкрити файл!\n";
        return 1;
    }

    double number;
    Queue queue;

    while (file >> number) {
        queue.push(number);
    }
    file.close();

    int n;
    cout << "Введіть число n: ";
    cin >> n;

    int fibN = fibonacci(n);

    DualList lists;
    lists.init(100, 10, 10);

    bool (*func_ptr)(double, int) = hasCommonDivisor;
    Node* current = queue.head;
    if (current) {
        do {
            if (current->value < n && func_ptr(current->value, n)) {
                lists.addToA(current->value);
            }
            else {
                lists.addToB(current->value);
            }
            current = current->next;
        } while (current != queue.head);
    }

    lists.printLists();

    queue.clear();
    lists.clear();

    return 0;
}