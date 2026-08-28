#include <iostream>
#include <list>
using namespace std;
void display(list<int> &l)
{
    for (auto it = l.begin(); it != l.end(); it++)
    {
        cout<<*it<<" ";
    }
    cout<<endl;
}
int main()
{
    list<int> list1 = {15, 3, 42, 8, 23, 42, 10};
    cout<<"The elements in the list are - ";
    display(list1);
    
    list1.push_front(99);
    list1.push_back(1);
    list1.remove(42);
    list1.sort();
    list1.reverse();
    cout<<"Edited reversed sorted list : ";
    display(list1);

    list<int> list2={50,60,70};
    list1.merge(list2);
    cout<<"Merged list - ";
    display(list1);
    return 0;
}