#include <iostream>
using namespace std;
int main() {
    int a[4]={1,2,3,4};
    int *p=a;
    for(int i=1;i<=4;i++)
    { 
        cout<<*(p++)<<endl;        
    }
return 0;
}