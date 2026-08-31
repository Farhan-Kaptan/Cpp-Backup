// Solves Majority Element (> N/2 times) using Brute Force, Set Optimization, Hash Map, and Moore's Voting Algorithm.
#include <iostream>
#include <vector>
#include <set>
#include <unordered_map>
using namespace std;

// 1. BRUTE FORCE APPROACH: Nested loops checking count for every element
// Time Complexity: O(N^2) | Space Complexity: O(1)
int majorityElement_1_BruteForce(vector<int>& nums) {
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

// 2. BRUTE FORCE OPTIMIZED: Skip already counted elements using std::set
// Time Complexity: O(N^2) worst case | Space Complexity: O(N)
int majorityElement_2_SetOptimization(vector<int>& nums) {
        int count;
        set<int> st;
        for (int i=0;i<nums.size();i++)
        {
            if(st.find(nums[i])!=st.end()) continue; // Skip if element was already processed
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

// 3. BETTER APPROACH: Hash Map Frequency Counting
// Time Complexity: O(N) average | Space Complexity: O(N)
int majorityElement_3_HashMap(vector<int>& nums) {
       unordered_map<int,int> hashmp;
       for(int i=0;i<nums.size();i++)
       {
        hashmp[nums[i]]++; // Increment frequency count
       }
       for(auto it: hashmp)
       {
        if(it.second>nums.size()/2) return it.first; // Check if frequency > N/2
       }
       return 0;
    }

// 4. OPTIMAL APPROACH: Boyer-Moore's Voting Algorithm
// Time Complexity: O(N) | Space Complexity: O(1)
int majorityElement_4_MooreVoting(vector<int>& nums) {
        int count=0;
        long long ele;
        for (int i=0;i<nums.size();i++)
        {
            if(count==0)
            {
                ele=nums[i]; // Pick candidate element
                count++;
            }
            else if(nums[i]==ele) count++; // Increment if same as candidate
            else count--;                  // Decrement if different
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

   int ans = majorityElement_4_MooreVoting(vec);
   cout<<"Majority Element : "<<ans<<endl;

   return 0;
}

/* 
  =============================================================================
  MAJORITY ELEMENT (> N/2 TIMES): COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. BRUTE FORCE APPROACH (Nested Loops):
     - Idea            : Count occurrences of every element using a secondary loop[cite: 7].
     - Time Complexity : O(N^2)[cite: 7]
     - Space Complexity: O(1)[cite: 7]

  2. BETTER APPROACH (Hash Map):
     - Idea            : Store element frequencies in `unordered_map`, then return the key with frequency > N/2[cite: 7].
     - Time Complexity : O(N) average [O(N^2) worst case][cite: 7]
     - Space Complexity: O(N) auxiliary space[cite: 7]

  3. OPTIMAL APPROACH (Boyer-Moore's Voting Algorithm):
     - Idea            : Since majority element appears > N/2 times, its count will outweigh all other elements combined[cite: 7].
     - Process         : Maintain `ele` and `count`[cite: 7]. If `count == 0`, assign current element to `ele`[cite: 7]. Increment `count` if `nums[i] == ele`, else decrement `count`[cite: 7].
     - Verification Step: If problem doesn't guarantee a majority element exists, run a second pass counting `ele` occurrences to verify `count > N/2`[cite: 7].
     - Time Complexity : O(N) (Single linear pass)[cite: 7]
     - Space Complexity: O(1) auxiliary space[cite: 7]
  =============================================================================
*/