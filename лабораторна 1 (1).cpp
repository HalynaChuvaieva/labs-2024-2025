#include <iostream>
#include <fstream>
#include <string>
#include <locale>
using namespace std;
struct Product {
    string name;
    double price;
    Product* next;
    Product* prev;
    Product(string n, double p) : name(n), price(p), next(nullptr), prev(nullptr) {}
};

struct CircularDoublyLinkedList {
    Product* head;
    CircularDoublyLinkedList() : head(nullptr) {}

    void addProduct(string name, double price) {
        Product* newProduct = new Product(name, price);
        if (!head) {
            head = newProduct;
            head->next = head;
            head->prev = head;
        }
        else {
            Product* tail = head->prev;
            tail->next = newProduct;
            newProduct->prev = tail;
            newProduct->next = head;
            head->prev = newProduct;
        }
    }
    void removeProduct(int index) {
        if (!head) return;

        Product* current = head;
        int count = 0;

        do {
            if (count == index) {
                if (current == head && current->next == head) {
                    delete current;
                    head = nullptr;
                    return;
                }

                current->prev->next = current->next;
                current->next->prev = current->prev;

                if (current == head) head = current->next;

                delete current;
                return;
            }
            current = current->next;
            count++;
        } while (current != head);
    }
    Product* findProduct(int index) {
        if (!head) return nullptr;
        Product* current = head;
        int count = 0;

        do {
            if (count == index) return current;
            current = current->next;
            count++;
        } while (current != head);

        return nullptr;
    }
    void display() {
        if (!head) {
            cout << "Список порожнiй.\n";
            return;
        }

        Product* current = head;
        do {
            cout << "Продукт: " << current->name << ", Цiна: " << current->price << " грн\n";
            current = current->next;
        } while (current != head);
    }
    void saveToFile(string filename) {
        ofstream file(filename, ios::binary);
        if (!file) {
            cout << "Помилка відкриття файлу!\n";
            return;
        }

        if (!head) return;

        Product* current = head;
        do {
            file.write((char*)&current->price, sizeof(double));
            size_t len = current->name.size();
            file.write((char*)&len, sizeof(size_t));
            file.write(current->name.c_str(), len);
            current = current->next;
        } while (current != head);

        file.close();
        cout << "Список збережено у файл " << filename << ".\n";
    }
    void loadFromFile(string filename) {
        ifstream file(filename, ios::binary);
        if (!file) {
            cout << "Помилка відкриття файлу!\n";
            return;
        }

        while (head) removeProduct(0);

        double price;
        size_t len;
        char buffer[100];

        while (file.read((char*)&price, sizeof(double))) {
            file.read((char*)&len, sizeof(size_t));
            file.read(buffer, len);
            buffer[len] = '\0';
            addProduct(string(buffer), price);
        }

        file.close();
        cout << "Список завантажено з файлу " << filename << ".\n";
    }
    int CountElements() {
        int count = 1;
        Product* temp = head->next;
        while (!head) {
            temp = temp->next;
            count++;
        }
        return count;
    }
};

void compareLists(CircularDoublyLinkedList& list1, CircularDoublyLinkedList& list2) {
    Product* node1 = list1.head;
    Product* node2 = list2.head;
    for (int i = 0; i < list1.CountElements(); i++) {
        for (int j = 0; j < list2.CountElements(); j++) {
            if (node1->price == node2->price || node1->name == node2->name) {

            }
        }
    }
}

int main() {
    setlocale(LC_CTYPE, "ukr");
    CircularDoublyLinkedList store1, store2;
    int choice, index;
    string name, filename;
    double price;

    while (true) {
        cout << "\nМеню:\n";
        cout << "1. Додати продукт у магазин 1\n";
        cout << "2. Додати продукт у магазин 2\n";
        cout << "3. Видалити продукт з магазину 1\n";
        cout << "4. Видалити продукт з магазину 2\n";
        cout << "5. Пошук продукту за iндексом (магазин 1)\n";
        cout << "6. Пошук продукту за iндексом (магазин 2)\n";
        cout << "7. Порiвняти продукти магазинiв\n";
        cout << "8. Зберегти список у файл (магазин 1)\n";
        cout << "9. Завантажити список з файлу (магазин 1)\n";
        cout << "10. Зберегти список у файл (магазин 2)\n";
        cout << "11. Завантажити список з файлу (магазин 2)\n";
        cout << "12. Вийти\n";
        cout << "Ваш вибiр: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Введiть назву продукту: ";
            cin >> name;
            cout << "Введiть цiну продукту: ";
            cin >> price;
            store1.addProduct(name, price);
            break;
        case 2:
            cout << "Введiть назву продукту: ";
            cin >> name;
            cout << "Введiть цiну продукту: ";
            cin >> price;
            store2.addProduct(name, price);
            break;
        case 3:
            cout << "Введiть iндекс продукту для видалення: ";
            cin >> index;
            store1.removeProduct(index);
            break;
        case 4:
            cout << "Введiть iндекс продукту для видалення: ";
            cin >> index;
            store2.removeProduct(index);
            break;
        case 5:
            cout << "Введiть iндекс продукту: ";
            cin >> index;
            if (Product* p = store1.findProduct(index)) {
                cout << "Знайдено: " << p->name << " - " << p->price << " грн\n";
            }
            else {
                cout << "Продукт не знайдено!\n";
            }
            break;
        case 6:
            cout << "Введiть iндекс продукту: ";
            cin >> index;
            if (Product* p = store2.findProduct(index)) {
                cout << "Знайдено: " << p->name << " - " << p->price << " грн\n";
            }
            else {
                cout << "Продукт не знайдено!\n";
            }
            break;
        case 7:
            compareLists(store1, store2);
            break;
        case 8:
            cout << "Введiть iм'я файлу: ";
            cin >> filename;
            store1.saveToFile(filename);
            break;
        case 9:
            cout << "Введiть iм'я файлу: ";
            cin >> filename;
            store1.loadFromFile(filename);
            break;
        case 10:
            cout << "Введiть iм'я файлу: ";
            cin >> filename;
            store2.saveToFile(filename);
            break;
        case 11:
            cout << "Введiть iм'я файлу: ";
            cin >> filename;
            store2.loadFromFile(filename);
            break;
        case 12:
            return 0;
        default:
            cout << "Неправильний вибір!\n";
        }
    }

    return 0;
}