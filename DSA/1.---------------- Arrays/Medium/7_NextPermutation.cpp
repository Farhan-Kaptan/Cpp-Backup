// Solves Next Permutation using the Lexicographical Algorithm (Find Breakpoint -> Swap Next Greater -> Reverse Tail).
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// 1. OPTIMAL APPROACH: Lexicographical Next Permutation Algorithm
// Time Complexity: O(N) | Space Complexity: O(1)
void nextPermutation_Optimal(vector<int>& nums) {
        int left_index = -1;
        // Step 1: Find the breakpoint (first index from right where nums[i] < nums[i+1])
        for (int i = nums.size() - 2; i >= 0; i--) 
            if (nums[i + 1] > nums[i]) {
                left_index = i;
                break;
            }

        // Step 2: If breakpoint exists, find next greater element from right and swap
        if (left_index != -1) {
            int right_index = -1;
            for (int i = nums.size() - 1; i > left_index; i--) 
                if (nums[i] > nums[left_index])
                {
                 swap(nums[i],nums[left_index]);
                 break;
                }
            // Step 3: Reverse the remaining tail to make it the smallest possible sequence
            sort(nums.begin()+left_index+1,nums.end());
        } 
        // Edge Case: Entire array is descending (e.g., [3, 2, 1]), return lowest permutation [1, 2, 3]
        else reverse(nums.begin(), nums.end());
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

   nextPermutation_Optimal(vec);

   cout<<"Next Permutation : [";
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

/* 
  =============================================================================
  NEXT PERMUTATION: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. BRUTE FORCE APPROACH (Generate All Permutations):
     - Idea            : Recursively generate all N! permutations in sorted order, find current array, return next index permutation.
     - Time Complexity : O(N! * N)
     - Space Complexity: O(N!) (To store all generated permutations)

  2. OPTIMAL APPROACH (3-Step Lexicographical Algorithm):
     - Step 1 (Find Breakpoint): Traverse from right to left to find first `nums[i] < nums[i+1]` (`left_index`).
     - Step 2 (Find Next Greater): Traverse from right to left to find first element `nums[i] > nums[left_index]` and swap them.
     - Step 3 (Reverse Suffix)   : Reverse elements from `left_index + 1` to end.

  3. COMPLEXITY ANALYSIS:
     +-------------------+-----------------------------------+-----------------------------------+
     | Metric            | Brute Force (Recursion)           | Optimal (Lexicographical Steps)   |
     +-------------------+-----------------------------------+-----------------------------------+
     | Time Complexity   | O(N! * N)                         | O(N)                              |
     | Space Complexity  | O(N!)                             | O(1) Auxiliary Space              |
     | Implementation    | Backtracking / STL `next_permutation`| Linear Scans + Reverse/Sort       |
     +-------------------+-----------------------------------+-----------------------------------+

  4. CODE OPTIMIZATION NOTE (`reverse` vs `sort`):
     - In your code, `sort(nums.begin()+left_index+1, nums.end());` is used.
     - Because everything to the right of `left_index` is guaranteed to be in strict descending order after Step 2, using `reverse(nums.begin()+left_index+1, nums.end())` achieves the exact same sorted result in O(N) linear time instead of O(N log N).
  =============================================================================
*/