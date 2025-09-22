#include <iostream>
#include <cstdlib>
using namespace std;
int main() {
	int a[20] = {};
	int sum = 0;
	for (int i = 0; i < 20; i++) {
		a[i] = 1 + rand() % 20;
		cout << a[i] << endl;
		if (a[i] % 2 != 0 && a[i] % 3 != 0 && a[i] % 5 != 0 && a[i] % 7 != 0) {
			sum += a[i];
		}
	}
	cout <<"sum: "<< sum;
}