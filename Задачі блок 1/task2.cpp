#include <iostream>
#include <sstream>
#include <stdexcept>

const int MAX_SIZE = 100;
int evaluateRPN(const std::string& expression) {
    int stack[MAX_SIZE];
    int top = -1; 

    std::istringstream iss(expression);
    std::string token;

    while (iss >> token) {
        if (isdigit(token[0]) || (token.size() > 1 && token[0] == '-')) {
            if (top >= MAX_SIZE - 1) throw std::runtime_error("Переповнення стеку!");
            stack[++top] = std::stoi(token);
        }
        else {
            if (top < 1) throw std::runtime_error("Помилка: недостатньо операндів!");
            int b = stack[top--];
            int a = stack[top--];

            if (token == "+") stack[++top] = a + b;
            else if (token == "-") stack[++top] = a - b;
            else if (token == "*") stack[++top] = a * b;
            else if (token == "/") {
                if (b == 0) throw std::runtime_error("Помилка: ділення на нуль!");
                stack[++top] = a / b;
            }
            else {
                throw std::runtime_error("Невідомий оператор: " + token);
            }
        }
    }

    if (top != 0) throw std::runtime_error("Помилка: залишилися зайві операнди!");

    return stack[top];
}

int main() {
    std::string expression = "3 4 + 2 * 7 /";
    try {
        std::cout << "Результат: " << evaluateRPN(expression) << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Помилка: " << e.what() << std::endl;
    }
    return 0;
}
