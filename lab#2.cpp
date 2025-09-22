#include <iostream>
using namespace std;
void reverse(int *num1)
{
    for (int i = 0; i < sizeof(num1); i++)
    {
        a = num1[i];
        b = num1[sizeof(num1) - i];
        num1[i] = b;
        num1[sizeof(num1) - i] = a;
    }
    return int * num1;
}
}
void multiplyArrays(int *num1, int *num2)
{

    int n1 = num1.size();

    int n2 = num2.size();

    for (int i = 0; i < n1; i++)
    {

        int carry = 0;

        for (int j = 0; j < n2; j++)
        {

            int prod = num1[i] * num2[j] + result[i + j] + carry;

            result[i + j] = prod % 10;

            carry = prod / 10;
        }
    }
}

int main()
{
    char *num_1_str;
    char *num_2_str;
    std::cout << "Введіть перше число";
    std::cin >> num_1_str;
    std::cout << num_1_str;
    std::cout << "Введіть друге число";
    std::cin >> num_2_str;
    std::cout << num_2_str;
    int l = sizeof(num_1_str);
    int s = sizeof(num_2_str);
    int *num_one = new int[l];
    for (int i = 0; i < l; i++)
    {
        num_one[i] = num_1_str[i] - '0';
    }
    int *num_two = new int[s];
    for (int i = 0; i < l; i++)
    {
        num_two[i] = num_2_str[i] - '0';
    }
    reverse(num_one);
    reverse(num_two);
    std::cout << num_one << num_two;
}