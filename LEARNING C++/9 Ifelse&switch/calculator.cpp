#include<iostream>
using namespace std; 
int main()
{
    float n1,n2; 
    char c;
    cout<<"Enter two numbers:";
    cin>>n1>>n2;
    cout<<"Enter operator:";
    cin>>c;
    switch (c)
    {
    case '+':
    {
           cout<<n1<<"+"<<n2<<"="<<n1+n2;
           break;
    }
    case '-':
    {
           cout<<n1<<"-"<<n2<<"="<<n1-n2;
           break;
    }
    case '*':
    {
           cout<<n1<<"*"<<n2<<"="<<n1*n2;
           break;
    }
    case '/':
    {
       if(n2==0)
       {cout<<"Division isn't possible.";}
       else
       { cout<<n1<<"/"<<n2<<"="<<n1/n2;}
           break;
    }
       
    
      default:
      cout<<"Operator isn't valid..";
        break;
    }
    return 0;
}