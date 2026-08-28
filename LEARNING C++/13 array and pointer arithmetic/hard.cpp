#include <iostream>
using namespace std;
int main() {
    int a[5] = {10, 20, 30, 40, 50};
    int *p1,*p2;
    p1 = a;
    p2 = &a[4];
    while(*p1!=*p2)
    { 
       *p1 = *p1 - *p2;
       *p2 = *p1 + *p2;
       *p1 = *p2 - *p1;
      *(p1++);
      *(p2--);
    }
    cout<<"Reversed array is:";
    for(int i=0; i<=4; i++)
    { 
        cout<<a[i]<<"\t";
    }
return 0;
}

