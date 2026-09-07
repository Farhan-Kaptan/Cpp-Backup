// Solves Subarray Sum Equals K using Brute Force O(N^3), Better O(N^2) Nested Loops, Fixed Sliding Window (Positives Only), Map Variants, and Standard Optimal Unordered Map.
#include <iostream>
#include <vector>
#include <map>
#include <unordered_map>
using namespace std;

// 1. ABSOLUTE BRUTE FORCE APPROACH: Triple Loop Subarray Sum Calculation
// Time Complexity: O(N^3) | Space Complexity: O(1) auxiliary space
int subarraySum_1_BruteForce_TripleLoop(vector<int>& nums, int k) {
        int count = 0;
        int sum=0;
        for(int i=0; i<nums.size(); i++)
         for(int j=i; j<nums.size();j++)
         {
             sum=0;
             for(int k=i;k<=j;k++)
              sum+=nums[k];
             if(sum==k) count++;
         }
    return count;
}

// 2. BETTER BRUTE FORCE APPROACH: Running Accumulator Dual Loop
// Time Complexity: O(N^2) | Space Complexity: O(1) auxiliary space
int subarraySum_2_Better_RunningSum(vector<int>& nums, int k) {
        int count = 0;
        int sum=0;
        for(int i=0; i<nums.size(); i++){ 
         sum=0;
         for(int j=i; j<nums.size();j++)
         {
             sum+=nums[j];
             if(sum==k) count++;
         }}
    return count;
}

// 3. USER APPROACH: Two Pointers / Sliding Window (Works ONLY for Non-Negative Integers)
// Time Complexity: O(N) | Space Complexity: O(1) auxiliary space
int subarraySum_3_User_SlidingWindow_PositivesOnly(vector<int>& nums, int k) {
    if (nums.empty()) return 0;

    int left = 0, right = 0;
    int sum = 0;
    int count = 0;
    int n = nums.size();

    while (right < n) {
        sum += nums[right];

        while (left <= right && sum > k) {
            sum -= nums[left];
            left++;
        }

        if (sum == k) {
            count++;
        }

        right++;
    }
    return count;
}

// 4. MAP ATTEMPT 1: Order-Dependent Hash Insertion (std::map)
// Time Complexity: O(N log N) | Space Complexity: O(N) auxiliary space
int subarraySum_4_Map_PreInsertion(vector<int>& nums, int k) {
      map<int,int > hash_sum;
      int count=0, sum=0;
      for(int i=0;i<nums.size();i++)
      {
        if(!hash_sum.contains(sum))
        hash_sum[sum]=1;
        else
        hash_sum[sum]++;
        sum += nums[i];
        if(hash_sum.contains(sum - k)) count += hash_sum[sum-k];
      }
      return count;
}

// 5. MAP ATTEMPT 2: Explicit Target Check & Post-Insertion (std::map)
// Time Complexity: O(N log N) | Space Complexity: O(N) auxiliary space
int subarraySum_5_Map_PostInsertion(vector<int>& nums, int k) {
      map<int,int > hash_sum;
      int count=0, sum=0;
      for(int i=0;i<nums.size();i++)
      {
        sum += nums[i];
        if(sum ==k ) count++;
        if(hash_sum.contains(sum - k)) count += hash_sum[sum-k];
        if(!hash_sum.contains(sum))
        hash_sum[sum]=1;
        else
        hash_sum[sum]++;
      }
      return count;
}

// 6. STANDARD OPTIMAL APPROACH: Prefix Sum + Unordered Map (Handles Negatives & Zeroes)
// Time Complexity: O(N) Average | Space Complexity: O(N) auxiliary space
int subarraySum_6_StandardOptimal_PrefixUnorderedMap(vector<int>& nums, int k) {
      unordered_map<int,int > hash_sum;
      hash_sum[0]=1;
      int count=0, sum=0;
      for(int i=0;i<nums.size();i++)
      {
       sum += nums[i];
       count += hash_sum[sum - k];
       hash_sum[sum] = hash_sum[sum]+1;
      }
      return count;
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

/* 
  =============================================================================
  SUBARRAY SUM EQUALS K: COMPLEXITY & REVISION NOTES
  =============================================================================

  1. BRUTE FORCE APPROACHES:
     - $O(N^3)$ Triple Loop : Recomputes sum from index $i$ to $j$ using a 3rd inner loop.
     - $O(N^2)$ Dual Loop   : Accumulates running sum dynamically as $j$ expands from $i$ to $N-1$.

  2. SLIDING WINDOW LIMITATION:
     - Two-pointer sliding window assumes strict monotonicity (adding an element strictly increases window sum).
     - Works ONLY for non-negative integers (positives + zeros).
     - Fails when array contains negative numbers because expanding `right` can decrease the sum.

  3. MAP IMPLEMENTATION EVOLUTION:
     - Attempt 1 (`setZeroes` style pre-insertion) inserts `sum` before calculation, requiring careful shift alignments.
     - Attempt 2 manually checks `sum == k` before checking map frequencies.
     - Optimal Variant uses base initialization `hash_sum[0] = 1`, eliminating explicit `sum == k` checks because a prefix sum equal to $k$ evaluates `0` directly (`sum - k = 0`).

  4. STANDARD OPTIMAL APPROACH (Prefix Sum + Hash Map):
     - Key Formula      : If `prefix_sum[i] - prefix_sum[j] = k`, then subarray from index $j+1$ to $i$ has sum $k$.
     - Look-Up Target   : At each element, check frequency of `sum - k` in map, then increment `hash_sum[sum]`.
     - Base Initialization: `hash_sum[0] = 1` accounts for sub-arrays starting at index 0.
     - Time Complexity  : $O(N)$ average time ($O(N \log N)$ if using `std::map`).
     - Space Complexity : $O(N)$ auxiliary space for prefix hash map.
  =============================================================================
*/