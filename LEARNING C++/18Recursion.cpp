#include <iostream>
using namespace std;
int getFibonacci(int a)
{ if(a<=0)
    { 
        return 0;
    }
  else if(a==1)
  {
        return 1;
  }
  
  else
    return getFibonacci(a-1) + getFibonacci(a-2);
}
int main() {
    int a;
    cout<<"Enter any number:";
    cin>>a;
    cout<<"The number at "<<a<<" position of Fibbonacci series is "<<getFibonacci(a);
    
return 0;
}