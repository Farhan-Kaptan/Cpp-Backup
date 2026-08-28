#include <iostream>
#include <cmath>
using namespace std;
bool Armstrong(int x)
{
    int number = x,x1=x, sum = 0, remainder = 0,digits=0;
    if (number<0) return 0;    
    if (number==0) return 1;    
    while (x1 != 0)
    {
        x1 = x1 / 10;
        digits++;
    }
    while (x != 0)
    {
        remainder = x % 10;
        x = x / 10;
        sum = sum + round(pow(remainder,digits ));
    }
    return number == sum;
}
int main()
{
    int num;
    cout << "Enter a Number : ";
    cin >> num;
    if (Armstrong(num))
        cout << num << " is an Armstrong Number.";
    else
        cout << num << " is not an Armstrong Number.";
    return 0;
}