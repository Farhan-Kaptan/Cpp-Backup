#include <iostream>
using namespace std;

int Fibonacci(int n)
{
    if(n <= 1) return n;
    return Fibonacci(n - 1) + Fibonacci(n - 2);
}
int main() {
    int n;
    cout << "Enter a number: ";
    cin >> n;
    cout << "Fibonacci term at " << n << " position is " << Fibonacci(n);
return 0;
}