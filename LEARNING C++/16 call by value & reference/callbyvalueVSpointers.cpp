#include <iostream>
using namespace std;
void swapwithpointer(int *a,int *b)
{ 
    int t;
    t=*a;
    *a=*b;
    *b=t; 
}
int main() {
    int x=11,y=22;
    swapwithpointer(&x,&y);
    cout<<"The value of x is "<<x<<endl<<"The value of y is "<<y;    
return 0;
}