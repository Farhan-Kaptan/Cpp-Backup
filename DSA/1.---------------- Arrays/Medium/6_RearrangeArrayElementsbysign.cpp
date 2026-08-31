// Solves Rearrange Array Elements by Sign using Brute Force (2 Separate Vectors) and Optimal Single-Pass Pointer Placement.
#include <iostream>
#include <vector>
using namespace std;

// 1. BRUTE FORCE APPROACH: Separate positive and negative numbers into 2 vectors, then merge
// Time Complexity: O(N) | Space Complexity: O(N)
vector<int> rearrangeArray_1_BruteForce(vector<int>& nums) 
{
        vector<int> neg_nums,pos_nums;
        for(int i:nums)
        {
            if(i<0) neg_nums.push_back(i); // Collect negative elements
            else    pos_nums.push_back(i); // Collect positive elements
        }
        int counter=0;
        for(int i=0;i<nums.size();i=i+2)
        {
            nums[i]=pos_nums[counter];     // Place positive at even indices (0, 2, 4...)
            nums[i+1]=neg_nums[counter]; // Place negative at odd indices (1, 3, 5...)
            counter++;
        }
        return nums;
    }

// 2. OPTIMAL APPROACH: Single-pass direct index placement using even/odd formula
// Time Complexity: O(N) | Space Complexity: O(N)
vector<int> rearrangeArray_2_Optimal(vector<int>& nums) {
       vector<int> expected_arr(nums.size());
       int pos_counter=0,neg_counter=0;
       for(int i:nums)
       {
        if(i>=0) 
        {
            expected_arr[2*pos_counter]=i; // Directly place positive element at even index
            pos_counter++;
        }
        else
       {
        expected_arr[2*neg_counter+1]=i;  // Directly place negative element at odd index
        neg_counter++;
       }
       }
       return expected_arr;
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

   vector<int> result = rearrangeArray_2_Optimal(vec);

   cout<<"Rearranged Array : [";
   for(int i=0 ; i<result.size();i++)
   {
   if (i==result.size()-1)
   {
   cout<<result[i];
   break;
   }
   cout<<result[i]<<", ";
   }
   cout<<"]"<<endl;

   return 0;
}

/* 
  =============================================================================
  REARRANGE ARRAY ELEMENTS BY SIGN: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. BRUTE FORCE APPROACH (Two Separate Vectors):
     - Idea            : Filter positives and negatives into two distinct vectors `pos_nums` and `neg_nums`. Fill original array using step-2 loop (`i = i + 2`).
     - Time Complexity : O(N) (Pass 1 to segregate, Pass 2 to fill)
     - Space Complexity: O(N) auxiliary space (Stores all N elements in 2 temporary vectors)

  2. OPTIMAL APPROACH (Single Pass Index Mapping):
     - Idea            : Maintain counters for positive and negative positions. Direct placement using:
                         * Positives -> Even Index: `2 * pos_counter`
                         * Negatives -> Odd Index : `2 * neg_counter + 1`
     - Time Complexity : O(N) (Single linear pass)
     - Space Complexity: O(N) (Stores final result vector)

  3. COMPLEXITY & EFFICIENCY COMPARISON:
     +-------------------+-----------------------------------+-----------------------------------+
     | Metric            | Brute Force (rearrangeArray_1)    | Optimal (rearrangeArray_2)        |
     +-------------------+-----------------------------------+-----------------------------------+
     | Time Complexity   | O(N)                              | O(N)                              |
     | Space Complexity  | O(N)                              | O(N)                              |
     | Total Passes      | 2 Linear Passes (Segregate + Fill)| 1 Linear Pass (Direct Placement)  |
     | Memory Allocation | Dynamic (multiple push_back resizes)| Pre-sized vector (zero reallocations)|
     +-------------------+-----------------------------------+-----------------------------------+
     - Practical Advantage of Optimal Approach: 
       * Single pass reduces operation count by 50%.
       * Pre-sizing `vector<int> expected_arr(nums.size())` avoids dynamic memory reallocation overhead caused by `push_back`.

  4. VARIETY 2 NOTE (Unequal number of Positives and Negatives):
     - If positive and negative counts are NOT equal, single-pass index mapping formula fails.
     - Fallback to Brute Force (2 separate vectors), append remaining elements of the larger list at the end.
  =============================================================================
*/