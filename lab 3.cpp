#include <iostream>
#include <cstdlib>

int intCompare(void* a, void* b) {
    return (*(int*)a - *(int*)b);
}

void insertionSort(void** arr, int size, int (*compare)(void*, void*)) {
    for (int i = 1; i < size; i++) {
        void* key = arr[i];
        int j = i - 1;

        while (j >= 0 && compare(arr[j], key) > 0) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void bucketSort(void** arr, int size, int (*compare)(void*, void*)) {
    if (size <= 0) return;

    const int bucketCount = 10;
    void** buckets[bucketCount];
    int bucketSizes[bucketCount] = { 0 };
    for (int i = 0; i < bucketCount; i++) {
        buckets[i] = (void**)malloc(size * sizeof(void*));
    }
    //200 100 176 120
    int minValue = *(int*)arr[0], maxValue = *(int*)arr[0];
    for (int i = 1; i < size; i++) {
        int val = *(int*)arr[i];
        if (val < minValue) minValue = val;
        if (val > maxValue) maxValue = val;
    }

    double range = (double)(maxValue - minValue) / bucketCount;

    for (int i = 0; i < size; i++) {
        int index = (int)((*(int*)arr[i] - minValue) / range);
        if (index == bucketCount) index--;

        buckets[index][bucketSizes[index]++] = arr[i]; 
    }
    int index = 0;

    for (int i = 0; i < bucketCount; i++) {
        if (bucketSizes[i] > 0) {
            insertionSort(buckets[i], bucketSizes[i], compare);
            for (int j = 0; j < bucketSizes[i]; j++) {
                arr[index++] = buckets[i][j];
            }
        }
        free(buckets[i]); 
    }
}

int main() {
    int data[] = { 29, 25, 3, 49, 9, 37, 21, 43 };
    const int size = sizeof(data) / sizeof(data[0]);
    void* arr[size];
    for (int i = 0; i < size; i++) {
        arr[i] = &data[i];
    }
    bucketSort(arr, size, intCompare);
    for (int i = 0; i < size; i++) {
        std::cout << *(int*)arr[i] << " ";
    }
    std::cout << std::endl;

    return 0;
}
