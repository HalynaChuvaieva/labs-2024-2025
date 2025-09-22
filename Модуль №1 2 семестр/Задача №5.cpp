#include <iostream>

struct Node {
    int value;
    Node* next;
};

struct HashNode {
    Node* key;
    int position;
    HashNode* next;
};

struct HashTable {
    static const int TABLE_SIZE = 100;
    HashNode* table[TABLE_SIZE];
};

void initHashTable(HashTable& hashTable) {
    for (int i = 0; i < hashTable.TABLE_SIZE; i++) {
        hashTable.table[i] = nullptr;
    }
}

int hashFunction(Node* key, int tableSize) {
    return (reinterpret_cast<unsigned long>(key)) % tableSize;
}

void insertHashTable(HashTable& hashTable, Node* key, int position) {
    int index = hashFunction(key, hashTable.TABLE_SIZE);
    HashNode* newNode = new HashNode{ key, position, hashTable.table[index] };
    hashTable.table[index] = newNode;
}

int searchHashTable(HashTable& hashTable, Node* key) {
    int index = hashFunction(key, hashTable.TABLE_SIZE);
    HashNode* current = hashTable.table[index];
    while (current != nullptr) {
        if (current->key == key)
            return current->position; 
        current = current->next;
    }
    return -1; 
}

int detectCycle(Node* head, HashTable& hashTable) {
    Node* current = head;
    int position = 1;

    while (current != nullptr) {
        int foundPosition = searchHashTable(hashTable, current);
        if (foundPosition != -1) {
            return foundPosition;
        }
        insertHashTable(hashTable, current, position);
        current = current->next;
        position++;
    }

    return -1; 
}

void append(Node*& head, int value) {
    Node* newNode = new Node{ value, nullptr };

    if (head == nullptr) {
        head = newNode;
        return;
    }

    Node* temp = head;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    temp->next = newNode;
}

int main() {
    Node* head = nullptr;
    HashTable hashTable;
    initHashTable(hashTable);

    append(head, 1);
    append(head, 2);
    append(head, 3);
    append(head, 4);
    append(head, 5);
    append(head, 6);

    Node* temp = head;
    Node* cycleNode = nullptr;

    int pos = 1;
    while (temp->next != nullptr) {
        if (pos == 3) cycleNode = temp;
        temp = temp->next;
        pos++;
    }
    temp->next = cycleNode; 

    int result = detectCycle(head, hashTable);

    if (result != -1) {
        std::cout << "Цикл починається з елемента під номером: " << result << std::endl;
    }
    else {
        std::cout << "Цикл не знайдено." << std::endl;
    }

    return 0;
}