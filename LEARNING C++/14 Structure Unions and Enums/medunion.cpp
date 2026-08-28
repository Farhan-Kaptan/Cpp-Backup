#include <iostream>
using namespace std;
union Money
{ 
    int rupees;
    char car;
    float pounds;
};
int main() {
    union Money x;
    x.rupees=20;
    cout<<"rupees:"<<x.rupees<<endl;
    x.pounds=1;
    cout<<"pounds:"<<x.pounds<<endl;
    cout<<"rupees:"<<x.rupees<<endl; //rupees here is giving a garbage value since union at a time will only take one variable in its scope and assign value to it if another variable inside it takes a value previos one gets a garbage value
    return 0;
}