#include <iostream>
using namespace std;
int** create_matrix(int ROWS, int COLUMNS) {
    int** result = new int*[ROWS];
    for (int i = 0; i < ROWS; i++) {
        result[i] = new int[COLUMNS];
    }
    return result;
}
void fill(int** matrix, int ROWS, int COLUMNS) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            matrix[i][j] = rand() % 100;
        }
    }
}
void print_matrix(int** matrix, int ROWS, int COLUMNS) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            std::cout << matrix[i][j] << " ";
        }
        std::cout << std::endl;
    }
}
void find(int** matrix, int ROWS, int COLUMNS, int a) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            if (matrix[i][j] == a) {
                std::cout << "Element " << a << " exists with indexes: [" << i << "][" << j << "]" << std::endl;
                return;
            }
        }
    }
    std::cout << "Element " << a << " does not exist!!" << std::endl;
}
int main() {
    int** m=create_matrix(7,7);
    fill(m,7,7);
    print_matrix(m,7,7);
    int k;
    cin>>k;
    find(m,7,7,k);
    return 0;
}