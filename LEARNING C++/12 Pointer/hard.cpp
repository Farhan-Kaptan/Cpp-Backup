#include <iostream>
using namespace std;
int main() {
    int num=99, *ptr, **doubleptr;
    ptr=&num;
    doubleptr=&ptr;
    **doubleptr=555;
    cout<<num;
return 0;
}