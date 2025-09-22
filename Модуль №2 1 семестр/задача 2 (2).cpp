#include <iostream>
#include <fstream>
#include <stack>
#include <string>

bool checkBrackets(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Не вдалося відкрити файл." << std::endl;
        return false;
    }

    std::stack<char> brackets;
    char ch;

    while (file.get(ch)) {
        if (ch == '{') {
            brackets.push(ch);
        }
        else if (ch == '}') {
            if (brackets.empty()) {
                return false; 
            }
            brackets.pop();
        }
    }

    file.close();
    return brackets.empty();
}

int main() {
    std::string filename;
    std::cout << "Введіть ім'я файлу: ";
    std::cin >> filename;

    if (checkBrackets(filename)) {
        std::cout << "Структура дужок коректна." << std::endl;
    }
    else {
        std::cout << "Структура дужок некоректна." << std::endl;
    }

    return 0;
}