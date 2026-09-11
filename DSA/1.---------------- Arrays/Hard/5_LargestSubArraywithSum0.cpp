#include <iostream>
#include <vector>
#include<unordered_map>
using namespace std;
int maxLength(vector<int>& arr) {
    // code here
    int max_len = 0;
        int n = arr.size();
        for(int i = 0; i < n; i++)
        for(int j = i; j < n; j++)
         { 
             int sum = 0;
            for(int k = i; k <= j; k++) sum += arr[k];
            if(sum == 0) max_len = max(max_len, j - i + 1);
        } 
        return max_len;
    }
int maxLength(vector<int>& arr) {
int max_len = 0;
        int n = arr.size();
        for(int i = 0; i < n; i++)
        {
         int sum = 0;
         for(int j = i; j < n; j++)
         { 
            sum += arr[j];
            if(sum == 0) max_len = max(max_len, j - i + 1);
         }
        }
        return max_len;
    }
int maxLength(vector<int>& arr) {
        // code here
        unordered_map<int, int> hash_mp;
        int max_len = 0;
        int sum = 0;
        for(int i = 0; i < arr.size(); i++)
        {
            sum += arr[i];
            if(sum == 0) max_len = max(max_len, i + 1);
            if(hash_mp.find(sum) != hash_mp.end())
             max_len = max(max_len, i - hash_mp[sum]);
            else hash_mp[sum] = i;
        }
        return max_len;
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


return 0;
}