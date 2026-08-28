#include <iostream>
using namespace std;
float calculateArea(float r)
{
   return 3.14*r*r;
}
float calculateArea(int length, int breadth)
{
    return length * breadth;
}
float calculateArea(int side)
{
    return side*side;
}
int main() {
    cout<<"Area of circle is "<<calculateArea(6.8f)<<endl;
    cout<<"Area of is rectangle "<<calculateArea(4,5)<<endl;
    cout<<"Area of is square "<<calculateArea(6)<<endl;
return 0;
}