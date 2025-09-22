#include <iostream>

struct Node {
    int data;
    Node* next;
};

struct DNode {
    int data;
    DNode* prev;
    DNode* next;
};

void append(Node** head, int new_data) {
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

DNode* filterList(Node* head, int n) {
    if (!head) return nullptr;

    DNode* dhead = nullptr;
    DNode* tail = nullptr;

    Node* temp = head;
    int index = 0;
    while (temp) {
        if (index % n != 0) {
            DNode* new_node = new DNode;
            new_node->data = temp->data;
            new_node->prev = tail;
            new_node->next = nullptr;

            if (tail) {
                tail->next = new_node;
            }
            else {
                dhead = new_node;
            }

            tail = new_node;
        }
        temp = temp->next;
        index++;
    }
    return dhead;
}

void printList(Node* head) {
    while (head) {
        std::cout << head->data << " -> ";
        head = head->next;
    }
    std::cout << "NULL" << std::endl;
}

void printDList(DNode* head) {
    while (head) {
        std::cout << head->data << " <-> ";
        head = head->next;
    }
    std::cout << "NULL" << std::endl;
}

int main() {
    Node* head = nullptr;
    append(&head, 1);
    append(&head, 2);
    append(&head, 3);
    append(&head, 4);
    append(&head, 5);
    append(&head, 6);
    append(&head, 7);
    append(&head, 8);

    std::cout << "Початковий список: ";
    printList(head);

    int n = 2;
    DNode* dhead = filterList(head, n);

    std::cout << "Новий двозв’язний список: ";
    printDList(dhead);

    return 0;
}
