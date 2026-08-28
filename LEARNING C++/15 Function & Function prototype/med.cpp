#include <iostream>
using namespace std;
bool isEven(int a)
{
    return (a%2==0);
}
int main() {
    for(int i=1;i<=10;i++)
    { 
        if(isEven(i)==1)
        cout<<i<<" is even\n";
        else
        cout<<i<<" is odd\n";

    }
return 0;
}