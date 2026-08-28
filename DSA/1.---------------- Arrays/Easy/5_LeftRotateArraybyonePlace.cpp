#include <iostream>
#include <vector>
using namespace std;
void Rotater(vector<int> &vec)
{
    int len=vec.size();
    int first_element=vec[0];
    for(int i=1;i<len;i++)
    {
        vec[i-1]=vec[i];
    }
    vec[len-1]=first_element;
}
int main() {
   vector<int> vec;
   int len;
   cout<<"Enter the length of Array : ";
   cin>>len;
   if(len<=0)
   {
     cout<<"Invalid Array Size.";
     return 0;
   }
   cout<<"Enter the elements of Array : ";
   for(int i=0 ; i<len;i++)
   {
       int temp_var;
       cin>>temp_var;
       vec.push_back(temp_var);
   }
   cout<<"Array before Rotation : [";
   for(int i=0 ; i<len;i++)
   {
    if (i==len-1)
    {
        cout<<vec[i];
        break;
    }
    cout<<vec[i]<<", ";
   }
   cout<<"]"<<endl;
   
   Rotater(vec);
   cout<<"Rotated Array         : [";
   for(int i=0 ; i<len;i++)
   {
    if (i==len-1)
    {
        cout<<vec[i];
        break;
    }
    cout<<vec[i]<<", ";
   }
   cout<<"]";
   
return 0;
}