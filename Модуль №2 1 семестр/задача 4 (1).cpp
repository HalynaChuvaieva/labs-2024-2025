#include <iostream>
#include <fstream>
#include <string>
std::string shiftString(const std::string& input, int N) {
    std::string result;
    for (char ch : input) {
        if (isalpha(ch)) {
            char base = islower(ch) ? 'a' : 'A';
            char shifted = (ch - base + N) % 26 + base;
            result += shifted;
        }
        else {
            result += ch;
        }
    }
    return result;
}

int main() {
    std::string input;
    int N;
    std::cout << "Введіть рядок: ";
    std::getline(std::cin, input);
    std::cout << "Введіть число N (від 1 до 26): ";
    std::cin >> N;

    if (N < 1 || N > 26) {
        std::cerr << "Число N має бути в діапазоні від 1 до 26." << std::endl;
        return 1;
    }
    std::string shiftedString = shiftString(input, N);
    std::ofstream outFile("output.txt");
    if (outFile.is_open()) {
        outFile << shiftedString;
        outFile.close();
        std::cout << "Результат записано у файл output.txt" << std::endl;
    }
    else {
        std::cerr << "Не вдалося відкрити файл для запису." << std::endl;
    }

    return 0;
}