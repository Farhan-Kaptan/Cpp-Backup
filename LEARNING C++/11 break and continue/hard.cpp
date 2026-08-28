#include <iostream>
using namespace std;
int main() {
    int n,sum=0;
    while(true)
    {
        cout<<"Enter a number: ";
        cin>>n;
        if(n<0)
        {
         continue;
        }
        else if(n==0)
        {
            break;
        }
        else 
        {
            sum=sum+n;
            cout<<"Sum: "<<sum<<"\n";
        }}
        cout<<"Infinite loop terminated. ";
return 0;
}