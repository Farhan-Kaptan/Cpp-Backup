// Solves Maximum Subarray Sum (Kadane's Algorithm) using O(N^3) Brute Force, O(N^2) Brute Force, and O(N) Optimal Approaches.
#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

// 1. ABSOLUTE BRUTE FORCE APPROACH: 3 Nested loops (Generates and sums all subarrays explicitly)
// Time Complexity: O(N^3) | Space Complexity: O(1)
int maxSubArray_1_BruteForce_N3(vector<int>& nums) {
    int maxsum = INT_MIN;
    int n = nums.size();
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            int sum = 0;
            for (int k = i; k <= j; k++) {
                sum += nums[k]; // Sum elements from index i to j
            }
            maxsum = max(maxsum, sum);
        }
    }
    return maxsum;
}

// 2. BRUTE FORCE OPTIMIZED: 2 Nested loops (Carries running sum)
// Time Complexity: O(N^2) | Space Complexity: O(1)
int maxSubArray_2_BruteForce_N2(vector<int>& nums) {
      if(nums.size()==1) return nums[0];
      long long maxsum=INT_MIN;
      for(int i=0;i<nums.size();i++)
      {
       long long sum = nums[i];
       for(int j=i+1;j<nums.size();j++)
       {
        maxsum=max(maxsum,sum);
        sum += nums[j];
       }
        maxsum=max(maxsum,sum);
      }
      return maxsum;
    }

// 3. OPTIMAL APPROACH: Kadane's Algorithm (Returns Max Sum)
// Time Complexity: O(N) | Space Complexity: O(1)
int maxSubArray_3_Kadanes(vector<int>& nums) {
        long long sum = 0, max_sum = INT_MIN;
        for (int i = 0; i < nums.size(); i++) {
            if(sum<0) sum=0; // Reset running sum if negative
            sum += nums[i];
            max_sum=max(max_sum,sum);
        }
        return max_sum;
    }

// 4. OPTIMAL EXTENSION: Kadane's Algorithm (Returns Start & End Indices)
// Time Complexity: O(N) | Space Complexity: O(1)
vector<int> maxSubArray_4_KadanesWithIndices(vector<int>& nums) {
    long long sum = 0, max_sum = INT_MIN;
    int start = 0, ansStart = -1, ansEnd = -1;

    for (int i = 0; i < nums.size(); i++) {
        if (sum == 0) start = i; // Record starting index of new window

        sum += nums[i];

        if (sum > max_sum) {
            max_sum = sum;
            ansStart = start;
            ansEnd = i;
        }

        if (sum < 0) {
            sum = 0;
        }
    }

    return {ansStart, ansEnd};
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
   
   cout<<"The maximum sum any of the subarray has is "<<maxSubArray_2_BruteForce_N2(vec)<<endl;
   
   vector<int> indices = maxSubArray_4_KadanesWithIndices(vec);
   cout<<"The maximum array is from index position "<<indices[0]<<" to "<<indices[1]<<".";
   
   return 0;
}

/* 
  =============================================================================
  MAXIMUM SUBARRAY SUM (KADANE'S ALGORITHM): COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. ABSOLUTE BRUTE FORCE APPROACH:
     - Idea            : Generate all pairs `(i, j)` and use a third loop `k` from `i` to `j` to calculate subarray sum.
     - Time Complexity : O(N^3)
     - Space Complexity: O(1)

  2. BETTER BRUTE FORCE APPROACH:
     - Idea            : Reuse the running sum of loop `j` instead of recomputing from index `i` every time[cite: 6].
     - Time Complexity : O(N^2)[cite: 6]
     - Space Complexity: O(1)[cite: 6]

  3. OPTIMAL APPROACH (Kadane's Algorithm):
     - Idea            : Carry a running `sum`[cite: 6]. If `sum < 0`, reset it to `0` because a negative sum will only diminish any future subarray sums[cite: 6].
     - Time Complexity : O(N) (Single pass)[cite: 6]
     - Space Complexity: O(1) auxiliary space[cite: 6]

  4. PRINTING SUBARRAY INDICES VARIANT:
     - Track `start` index whenever `sum` resets to 0.
     - Update `ansStart = start` and `ansEnd = i` whenever `sum > max_sum`.
  =============================================================================
*/