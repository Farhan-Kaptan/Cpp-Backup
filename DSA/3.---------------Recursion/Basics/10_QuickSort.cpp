#include <iostream>
#include <vector>
using namespace std;
int Quick(vector<int> &vec, int low, int high)
{
    int pivot = vec[low];
    int i = low, j = high;
    while(i < j)
    {
        while(i <= high - 1 && vec[i] <= pivot) i++;
        while(j >= low + 1 && vec[j] > pivot) j--;
        if(i < j) swap(vec[i], vec[j]);
    }
    swap(vec[low], vec[j]);
    return j;
}
void QuickSort(vector<int> &vec, int low, int high)
{
    if(low >= high) return;
    int p = Quick(vec, low, high);
    QuickSort(vec, low, p - 1);
    QuickSort(vec, p + 1, high);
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

   QuickSort(vec, 0, len - 1);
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