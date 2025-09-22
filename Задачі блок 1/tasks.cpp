#include <iostream>
using namespace std;
int find(int arr[], int size) {
    int result = 0;
    for (int i = 0; i < size; i++) {
        result ^= arr[i];
    }
    return result;
}
int main() {
    int arr[] = { 4, 1, 2, 1, 2 };
    int size = 5;
    cout << find(arr, size) << endl;
    return 0;

}
