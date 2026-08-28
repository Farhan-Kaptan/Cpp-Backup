#include <iostream>
using namespace std;
void Example(int n)
{
    if (n>=1)
    {cout<<"aliakbar Paani Pilade."<<n<<endl;
    Example(n-1);}
    
}
int main() {
    int n;
    cin>>n;
    Example(n);
return 0;
}