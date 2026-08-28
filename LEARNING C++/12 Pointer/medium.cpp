#include <iostream>
using namespace std;
int main() {
    int a=5, b=10, *p1, *p2, sum;
    p1=&a;
    p2=&b;
    sum=*p1+*p2;
    cout<<sum;
    return 0;
}