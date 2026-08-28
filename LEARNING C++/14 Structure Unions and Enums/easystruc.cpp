#include <iostream>
using namespace std;
typedef struct Employee
{ 
    int id;
    char favChar;
    float salary;
}em;
int main() {
em akash;
akash.id=100;
akash.favChar='a';
akash.salary=482616.56;
cout<<"The ID of Akash is "<<akash.id<<endl;
cout<<"The favourite character of Akash is "<<akash.favChar<<endl;
cout<<"The salary of Akash is "<<akash.salary<<endl;
return 0;
}