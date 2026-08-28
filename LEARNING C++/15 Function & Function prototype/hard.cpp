#include <iostream>
using namespace std;
int power(int x , int n)
{ 
    int a;
    a=x;
    for(int i=1;i<n;i++)
    {
        x=x*a;
    }
    return x;
}
int main() {
    int x,n;
    cout<<"Enter Base number:";
    cin>>x;
    cout<<"Enter Exponent:";
    cin>>n;
    cout<<endl<<x<<"^"<<n<<"="<<power(x,n);

return 0;
}