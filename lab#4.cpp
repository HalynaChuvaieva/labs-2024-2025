#include <iostream>
#include "myheader.h"
using namespace std;
int main()
{
    double x, eps;
    cout << "Введіть значення аргументу" << endl;
    cin >> x;
    cout << "Введіть значення аргументу" << endl;
    cin >> eps;
    cin >> x;
    sh(x, eps);
}

*myheader.h *

 double
 sh(double x, double eps)
{
    double cur = x ^ 3 / (2 * 3);
    double sum = x;
    double next = cur;
    while (next >= eps)
    {
        int i = 3;
        next = cur * x ^ 2 / (i + 1) * (i + 2);
        sum += next;
        next++;
        i += 2;
    }
    cout << "sh(x) = " << sum;
}
