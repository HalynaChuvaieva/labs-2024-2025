#include <iostream>
using namespace std;

void printDigits(int N) {
    if (N < 10) {
        cout << N << " ";
    }
    else {
        printDigits(N / 10);
        cout << N % 10 << " ";
    }
}

int main() {
    int N;
    cout << "Введіть число: ";
    cin >> N;
    printDigits(N);
    return 0;
}