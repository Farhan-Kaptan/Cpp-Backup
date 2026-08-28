#include <iostream>
using namespace std;
int main() {
    int var=50,*p;
    p=&var;
    cout<<"Memory location p is pointing toward is "<<p;
    cout<<"\nValue in the memory location p is pointing toward is "<<*p;
return 0;
}