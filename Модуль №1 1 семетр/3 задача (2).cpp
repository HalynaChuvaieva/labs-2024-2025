#include <iostream>
using namespace std;
void selection_sort(int* a, int N) {
    for (int i = 0; i < N; i++) {
        int min_value = a[i];
        int min_index = i;
        for (int j = i + 1; j < N; j++) {
            if (a[j] < min_value) {
                min_value = a[j];
                min_index = j;
            }
        }
        a[min_index] = a[i]; // 7 2 9 12 1 -> 7 2 9 12 7
        a[i] = min_value; // 7 2 9 12 1 -> 1 2 9 12 7
    }
}

int main() {
    int N=20;
    int*a=new int[N];
    for(int i = 0; i < N; i++){
        a[i]=rand() % 100;
        cout<<a[i]<<"  ";
    }
    cout<<""<<endl;
    selection_sort(a,N);
    cout<<"Відсортований масив:"<<endl;

    for(int i = 0; i < N; i++){
        cout<<a[i]<<"  "<<endl;
    }
    cout<<"Максимальний елемент:  "<<a[N-1]<<endl;
    int k=0;
    for(int i = 0; i < N; i++){
        if (a[i]==a[N-1]){
            k++;
        }
    }
    cout<<"Кількість входження максимального елемента до масиву:"<<k;
    return 0;
}