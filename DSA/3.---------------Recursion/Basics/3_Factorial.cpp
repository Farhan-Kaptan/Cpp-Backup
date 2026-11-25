#include <iostream>
using namespace std;

int Factorial_func(int n)
{
    if(n <= 1) return 1;
    return n * Factorial_func(n - 1);
}

int Factorial_para(int n, int fact)
{
    if(n <= 1) return fact;
    return Factorial_para(n - 1, fact * n);
}
int main() {
    int n;
    cout << "Enter a number: ";
    cin >> n;

    // Using Parameterized function
    cout << "Factorial of " << n << " is " << Factorial_para(n, 1) << endl;
    // Using Functional recursion
    cout << "Factorial of " << n << " is " << Factorial_func(n);
return 0;
}