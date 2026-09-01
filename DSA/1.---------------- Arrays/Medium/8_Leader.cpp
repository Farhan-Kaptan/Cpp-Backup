// Solves Leaders in an Array using Brute Force and Optimal Right-to-Left Traversal.
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// 1. BRUTE FORCE APPROACH: Double loop checking if every element is greater than all right elements
// Time Complexity: O(N^2) | Space Complexity: O(1) auxiliary (excluding output vector)
vector<int> leaders_1_BruteForce(vector<int>& nums) {
    vector<int> ans;
    int n = nums.size();
    for (int i = 0; i < n; i++) {
        bool isLeader = true;
        for (int j = i + 1; j < n; j++) {
            if (nums[j] >= nums[i]) {
                isLeader = false;
                break;
            }
        }
        if (isLeader) {
            ans.push_back(nums[i]);
        }
    }
    return ans;
}

// 2. OPTIMAL APPROACH: Right-to-Left max element tracking with O(N) reverse
// Time Complexity: O(N) | Space Complexity: O(1) auxiliary (excluding output vector)
vector<int> leaders_2_Optimal(vector<int>& nums) {
    int pre_temp_leader = nums[nums.size() - 1]; // Rightmost element is always a leader
    vector<int> ans_vec;
    ans_vec.push_back(pre_temp_leader);
    
    for (int i = nums.size() - 2; i >= 0; i--) {
        if (nums[i] > pre_temp_leader) {
            pre_temp_leader = nums[i];
            ans_vec.push_back(pre_temp_leader); // O(1) placement at end
        }
    }
    
    reverse(ans_vec.begin(), ans_vec.end()); // O(N) single pass to restore left-to-right order
    return ans_vec;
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

   vector<int> result = leaders_2_Optimal(vec);

   cout<<"Leaders : [";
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
  LEADERS IN AN ARRAY: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. BRUTE FORCE APPROACH (Nested Loops):
     - Idea            : For every index `i`, run a second loop `j` from `i+1` to `N-1`. If no element to the right is greater than or equal to `nums[i]`, it is a leader.
     - Time Complexity : O(N^2)
     - Space Complexity: O(1) auxiliary space

  2. OPTIMAL APPROACH (Right-to-Left Max Tracking):
     - Idea            : Traverse array backwards starting from `N-2`. Keep track of `pre_temp_leader` (maximum element seen so far from the right).
     - Condition       : If `nums[i] > pre_temp_leader`, then `nums[i]` is strictly greater than all elements to its right. Update `pre_temp_leader` and append to `ans_vec`.
     - Order Restore   : Reverse `ans_vec` once at the end to output elements in original left-to-right sequence.

  3. COMPLEXITY & EFFICIENCY COMPARISON:
     +-------------------+-----------------------------------+-----------------------------------+
     | Metric            | Brute Force                       | Right-to-Left (push_back+reverse) |
     +-------------------+-----------------------------------+-----------------------------------+
     | Time Complexity   | O(N^2)                            | O(N)                              |
     | Space Complexity  | O(1) Auxiliary                    | O(1) Auxiliary                    |
     | Insertion Overhead| O(1) push_back per element        | O(1) push_back + O(N) reverse     |
     +-------------------+-----------------------------------+-----------------------------------+

  4. CODE OPTIMIZATION NOTE (`insert` vs `push_back + reverse`):
     - Avoid `ans_vec.insert(ans_vec.begin(), val)` because shifting elements on every insert costs O(K) per call, making overall time complexity O(N^2).
     - Prefer `ans_vec.push_back(val)` inside the loop (O(1)) followed by `reverse()` at the end to guarantee strict linear time O(N).
  =============================================================================
*/