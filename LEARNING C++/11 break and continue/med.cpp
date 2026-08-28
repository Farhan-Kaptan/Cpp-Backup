#include <iostream>
using namespace std;
int main() {
    int i=1;
    for(i=1;i<=15;i++)
    {
        if(i%4==0)
        {continue;}
        cout<<i<<"\t";
}
return 0;
}