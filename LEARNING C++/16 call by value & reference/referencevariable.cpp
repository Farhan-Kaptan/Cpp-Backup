#include <iostream>
using namespace std;
int  incrementbyten(int &num)
{
   num=num + 10;
return num;
}
int main() {
    int a=10;
cout<<incrementbyten(a);
return 0;
}