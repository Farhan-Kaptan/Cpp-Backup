#include<iostream>
using namespace std;

int sum_calculator_para(int n, int sum)
{
    if(n == 0) return sum;
    return sum_calculator_para(n - 1, sum + n);
}

int sum_calculator_func(int n)
{
    if (n == 0) return 0;
    return n + sum_calculator_func(n - 1);
}
int main()
{
    int n;
    cout << "Enter a number: ";
    cin >> n;

    // Using parameterized recursion
    cout << "Sum of first " << n << " numbers is " << sum_calculator_para(n, 0) << endl;
    
    // Using functional recursion
    cout << "Sum of first " << n << " numbers is " << sum_calculator_func(n) << endl;
    return 0;
}