#include <iostream>

struct DNode {
    int data;
    DNode* prev;
    DNode* next;
};

void appendD(DNode** head, int new_data) {
    DNode* new_node = new DNode;
    new_node->data = new_data;
    new_node->next = nullptr;
    new_node->prev = nullptr;

    if (*head == nullptr) {
        *head = new_node;
        return;
    }

    DNode* last = *head;
    while (last->next != nullptr) {
        last = last->next;
    }
    last->next = new_node;
    new_node->prev = last;
}

int* mergeAndReverse(DNode* head1, DNode* head2, int& size) {
    DNode* temp1 = head1;
    DNode* temp2 = head2;
    size = 0;
    while (temp1) {
        size++;
        temp1 = temp1->next;
    }
    while (temp2) {
        size++;
        temp2 = temp2->next;
    }

    int* result = new int[size];
    temp1 = head1;
    temp2 = head2;
    int index = 0;

    while (temp1 && temp2) {
        if (temp1->data < temp2->data) {
            result[index++] = temp1->data;
            temp1 = temp1->next;
        }
        else {
            result[index++] = temp2->data;
            temp2 = temp2->next;
        }
    }
    while (temp1) {
        result[index++] = temp1->data;
        temp1 = temp1->next;
    }
    while (temp2) {
        result[index++] = temp2->data;
        temp2 = temp2->next;
    }

    for (int i = 0; i < size / 2; i++) {
        int temp = result[i];
        result[i] = result[size - i - 1];
        result[size - i - 1] = temp;
    }

    return result;
}

void printDList(DNode* head) {
    while (head) {
        std::cout << head->data << " <-> ";
        head = head->next;
    }
    std::cout << "NULL" << std::endl;
}

int main() {
    DNode* head1 = nullptr;
    DNode* head2 = nullptr;

    appendD(&head1, 1);
    appendD(&head1, 3);
    appendD(&head1, 5);
    appendD(&head1, 7);

    appendD(&head2, 2);
    appendD(&head2, 4);
    appendD(&head2, 6);
    appendD(&head2, 8);

    std::cout << "Перший двозв’язний список: ";
    printDList(head1);

    std::cout << "Другий двозв’язний список: ";
    printDList(head2);

    int size = 0;
    int* mergedArray = mergeAndReverse(head1, head2, size);

    std::cout << "Об’єднаний масив у зворотному порядку: ";
    for (int i = 0; i < size; i++) {
        std::cout << mergedArray[i] << " ";
    }
    std::cout << std::endl;

    delete[] mergedArray;

    return 0;
}
