#include <iostream>

struct Node {
    int data;
    Node* next;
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

void reverseValues(Node* head) {
    if (!head) return;

    Node* temp = head;
    int count = 0;
    while (temp) {
        count++;
        temp = temp->next;
    }

    int* values = new int[count];
    temp = head;

    for (int i = 0; i < count; i++) {
        values[i] = temp->data;
        temp = temp->next;
    }

    temp = head;
    for (int i = count - 1; i >= 0; i--) {
        temp->data = values[i];
        temp = temp->next;
    }

    delete[] values;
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
    append(&head, 1);
    append(&head, 2);
    append(&head, 3);
    append(&head, 4);
    append(&head, 5);

    std::cout << "Початковий список: ";
    printList(head);

    reverseValues(head);

    std::cout << "Розгорнутий список: ";
    printList(head);

    return 0;
}
