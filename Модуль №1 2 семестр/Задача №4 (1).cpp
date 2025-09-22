#include <iostream>
#include <cmath>

struct HashNode {
    double key;
    HashNode* next;
};

struct HashTable {
    static const int SIZE = 100;
    HashNode* table[SIZE];

    HashTable() {
        for (int i = 0; i < SIZE; i++) {
            table[i] = nullptr;
        }
    }

    int hashFunction(double key) {
        return static_cast<int>(key) % SIZE;
    }

    void insert(double key) {
        int hashIndex = hashFunction(key);
        HashNode* newNode = new HashNode{ key, table[hashIndex] };
        table[hashIndex] = newNode;
    }

    bool search(double key) {
        int hashIndex = hashFunction(key);
        HashNode* entry = table[hashIndex];
        while (entry) {
            if (std::abs(entry->key - key) < 1e-9) { 
                return true;
            }
            entry = entry->next;
        }
        return false;
    }
};

struct Node {
    double data;
    Node* next;
};

void append(Node** head, double new_data) {
    Node* new_node = new Node;
    new_node->data = new_data;
    new_node->next = nullptr;

    if (*head == nullptr) {
        *head = new_node;
        return;
    }

    Node* last = *head;
    while (last->next != nullptr) {
        last = last->next;
    }
    last->next = new_node;
}

bool hasPairWithSum(Node* head, double target) {
    HashTable seen;

    while (head) {
        double complement = target - head->data;
        if (seen.search(complement)) {
            return true;
        }
        seen.insert(head->data);
        head = head->next;
    }
    return false;
}

void printList(Node* head) {
    while (head) {
        std::cout << head->data << " -> ";
        head = head->next;
    }
    std::cout << "NULL" << std::endl;
}

int main() {
    Node* head = nullptr;

    append(&head, 1.5);
    append(&head, 2.3);
    append(&head, 4.1);
    append(&head, 5.7);
    append(&head, 7.9);

    std::cout << "Однозв’язний список: ";
    printList(head);

    double target = 6.4;
    if (hasPairWithSum(head, target)) {
        std::cout << "Є пара з сумою " << target << std::endl;
    }
    else {
        std::cout << "Пари з сумою " << target << " немає" << std::endl;
    }

    return 0;
}
