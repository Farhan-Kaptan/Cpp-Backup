#include <iostream>
#include <vector>
using namespace std;
void Merge(vector<int> &vec, int low ,int mid, int high)
{
    int i = low, j = mid + 1;
    vector<int> temp;
    while(i <= mid && j <= high)
    {
        if(vec[i] <= vec[j]) temp.push_back(vec[i++]);
        else temp.push_back(vec[j++]);
    }
    while(i <= mid) temp.push_back(vec[i++]);
    while(j <= high) temp.push_back(vec[j++]);
    for(int i = low; i <= high; i++) vec[i] = temp[i -low];
}
void MergeSort(vector<int> &vec, int low, int high)
{
    if(low >= high) return;
    int mid = (low + high) / 2;
    MergeSort(vec, low, mid);
    MergeSort(vec, mid + 1, high);
    Merge(vec, low, mid, high);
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

   cout<<"Array : [";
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

   
   MergeSort(vec,0, len - 1);
   cout<<"Sorted Array : [";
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
return 0;
}