// Solves Sort Colors (0s, 1s, 2s) using Brute Force, Better, and Optimal approaches.
#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

// 1. BRUTE FORCE APPROACH: Bubble Sort
// Time Complexity: O(N^2) | Space Complexity: O(1)
void sortColors_1_BruteForce(vector<int>& nums) {
    int len=nums.size();
    for(int i=0;i<len-1;i++)
    {
        for(int j=1;j<len-i;j++)
        {
            if(nums[j]<nums[j-1]) swap(nums[j],nums[j-1]); // Swap out-of-order elements
        }
    }
}

// 2. BETTER APPROACH: Frequency Counting Array
// Time Complexity: O(N) | Space Complexity: O(1)
void sortColors_2_Better(vector<int>& nums) {
    int len=nums.size(); // Store length of vector
    int arr[3]={};       // Frequency array for 0, 1, and 2
    for(int i=0;i<len;i++)
    {
        arr[nums[i]]++;  // Increment count of current element
    }
    int i=0,j=0;
    while(i<len)
    {
         if(arr[j]>0)
        {
         nums[i++]=j;    // Overwrite element in array
         arr[j]--;       // Decrement frequency count
        }
        if(arr[j]==0) j++; // Move to next number (0 -> 1 -> 2)
    }
}

// 3. OPTIMAL APPROACH: Dutch National Flag (DNF) Algorithm
// Time Complexity: O(N) | Space Complexity: O(1)
void sortColors_3_Optimal(vector<int>& nums) {
    int left=0,mid=0,right=nums.size()-1; // Initialize 3 pointers
    while(mid<=right)
    {
        if(nums[mid]<=1)
        {
            if(nums[mid]==0)
            {swap(nums[left],nums[mid]); // Swap 0 to the left section
            left++;}
            mid++;
        }
        else
        {
            swap(nums[mid],nums[right]); // Swap 2 to the right section
            right--;
        }
    }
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

   sortColors_3_Optimal(vec);

   cout<<"]"<<endl;

   return 0;
}

/* 
  =============================================================================
  SORT COLORS (0s, 1s, 2s): COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. BRUTE FORCE APPROACH (Bubble Sort):
     - Idea            : Compare adjacent elements and swap them if out of order[cite: 4].
     - Time Complexity : O(N^2)[cite: 4]
     - Space Complexity: O(1)[cite: 4]

  2. BETTER APPROACH (Frequency Counting Array):
     - Idea            : Count frequencies of 0, 1, and 2 in pass 1, then overwrite original array elements sequentially in pass 2[cite: 4].
     - Time Complexity : O(N) (Two linear passes)[cite: 4]
     - Space Complexity: O(1) (Fixed array of size 3)[cite: 4]

  3. OPTIMAL APPROACH (Dutch National Flag Algorithm):
     - Idea            : Single-pass algorithm dividing array into 4 distinct regions using 3 pointers (`left`, `mid`, `right`)[cite: 4].
     - Pointer Rules   :
         * `[0 ... left-1]`   : Contains only 0s[cite: 4]
         * `[left ... mid-1]` : Contains only 1s[cite: 4]
         * `[mid ... right]`  : Unsorted active window[cite: 4]
         * `[right+1 ... N-1]`: Contains only 2s[cite: 4]
     - Time Complexity : O(N) (Single linear pass)[cite: 4]
     - Space Complexity: O(1) auxiliary space[cite: 4]
  =============================================================================
*/