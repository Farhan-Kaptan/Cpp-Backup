#include <iostream>
#include <vector>
#include<unordered_map>
using namespace std;
int singleNumber_1(vector<int>& nums) {
        int len = nums.size();
        bool flag;
        for (int i = 0; i < len; i++) {
            flag = false;
            for (int j = 0; j < len; j++) {
                if (i!=j && nums[i] == nums[j]) {
                    flag = true;
                    break;
                }
            }
            if (!flag)
                return nums[i];
        }
        return -1;
    }
int singleNumber_2(vector<int>& nums) {
      unordered_map<int,int> mp;
      for(int i: nums)
      {
        mp[i]++;
      }  
      for(auto i:mp)
      {
        if(i.second<2) return i.first;
      }
      return -1;
    }
int singleNumber_3(vector<int>& nums) {
        int XOR=0;
        for(int i:nums)
        {
            XOR ^= i;
        }
        return XOR;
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

cout<<singleNumber_2(vec)<<" is the only number which has occured one time in array.";
return 0;
}