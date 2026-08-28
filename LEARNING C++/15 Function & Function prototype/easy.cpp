#include <iostream>
using namespace std;
int sum(int a, int b);
int main() {
    int x,y;
    cout<<"Enter two numbers:";
    cin>>x>>y;
    cout<<"The sum is:"<<sum(x,y);
return 0;
}
int sum(int a, int b)
{
    return a + b;
}