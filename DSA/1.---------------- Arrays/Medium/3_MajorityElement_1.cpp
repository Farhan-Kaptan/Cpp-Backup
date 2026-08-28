#include <iostream>
#include <vector>
#include<set>
#include<unordered_map>
using namespace std;
int majorityElement_1(vector<int>& nums) {
        int count;
        for (int i=0;i<nums.size();i++)
        {
            count=0;
            for(int j=0;j<nums.size();j++)
            {
                if(nums[i]==nums[j]) count++;
            }
            if(count>nums.size()/2) return nums[i];
        }
        return 0;
    }
int majorityElement_2(vector<int>& nums) {
        int count;
        set<int> st;
        for (int i=0;i<nums.size();i++)
        {
            if(st.find(nums[i])!=st.end()) continue;
            st.insert(nums[i]);
            count=0;
            for(int j=0;j<nums.size();j++)
            {
                if(nums[i]==nums[j]) count++;
            }
            if(count>nums.size()/2) return nums[i];
        }
        return 0;
    }
  int majorityElement_3(vector<int>& nums) {
       unordered_map<int,int> hashmp;
       for(int i=0;i<nums.size();i++)
       {
        hashmp[nums[i]]++;
       }
       for(auto it: hashmp)
       {
        if(it.second>nums.size()/2) return it.first;
       }
       return 0;
    }
    int majorityElement_4(vector<int>& nums) {
        int count=0;
        long long ele;
        for (int i=0;i<nums.size();i++)
        {
            if(count==0)
            {
                ele=nums[i];
                count++;
            }
            else if(nums[i]==ele) count++;
            else count--;            
        }
        //There is need to recheck whether the element ele is actually majority or not 
        //as if the array if there is no majority then we have to return-1 
        //but here it is stated that there is always a majority 
        return ele;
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