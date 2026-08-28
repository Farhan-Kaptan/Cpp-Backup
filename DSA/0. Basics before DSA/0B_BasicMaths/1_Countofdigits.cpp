#include <iostream>
using namespace std;
int main() {
    int num ,count=0,num_copy;
    cout<<"Enter a number : ";
    cin>>num;
    num_copy=num;
    while(num!=0)
    {
        num=num/10;
        count++;
    }
    cout<<"The Number of Digits in "<<num_copy<<" is "<<count;
return 0;
}