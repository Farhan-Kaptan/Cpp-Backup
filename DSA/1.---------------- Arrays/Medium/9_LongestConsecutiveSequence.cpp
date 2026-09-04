// Solves Longest Consecutive Sequence using Brute Force, Sorting, User Set Approach, and Standard Hash Set Optimal Approach.
#include <iostream>
#include <vector>
#include <set>
#include <unordered_set>
#include <algorithm>
#include <climits>
using namespace std;

// Helper function for Brute Force approach
bool linearSearch(vector<int>& nums, int num) {
    for (int i = 0; i < nums.size(); i++) {
        if (nums[i] == num) return true;
    }
    return false;
}

// 1. ABSOLUTE BRUTE FORCE APPROACH: Check consecutive elements for every number
// Time Complexity: O(N^2) | Space Complexity: O(1)
int longestConsecutive_1_BruteForce(vector<int>& nums) {
    if (nums.size() == 0) return 0;
    int longest = 1;
    for (int i = 0; i < nums.size(); i++) {
        int x = nums[i];
        int count = 1;
        while (linearSearch(nums, x + 1) == true) {
            x += 1;
            count += 1;
        }
        longest = max(longest, count);
    }
    return longest;
}

// 2. BETTER APPROACH: Sorting
// Time Complexity: O(N log N) | Space Complexity: O(1)
int longestConsecutive_2_Better_Sorting(vector<int>& nums) {
       if(nums.size()==0) return 0;
       sort(nums.begin(),nums.end());
       int current_seq=1,longest_seq=0;
       for(int i=1;i<nums.size();i++)
       {
        if(nums[i-1]+1==nums[i]) current_seq++;
        else if(nums[i-1]==nums[i]) continue; // Skip duplicates
        else
        {
            longest_seq=max(longest_seq,current_seq);
            current_seq=1;
        }
       }
        longest_seq=max(longest_seq,current_seq);
       return longest_seq;
}

// 3. USER APPROACH: Ordered Set (std::set)
// Time Complexity: O(N log N) | Space Complexity: O(N)
int longestConsecutive_3_UserApproach_OrderedSet(vector<int>& nums) {
        if(nums.size()==0) return 0;
        set<int> st;
        for(int i:nums) st.insert(i); // O(N log N) due to ordered set insertion
        int pre_element=INT_MIN;
        int longest_seq=1,current_seq=1;
        for(int i:st)
        {
            if(pre_element+1==i) current_seq++;
            else
            {
                longest_seq=max(longest_seq,current_seq);
                current_seq=1;
            }
            pre_element=i;
        }
        longest_seq=max(longest_seq,current_seq);
        return longest_seq;
    }

// 4. STANDARD OPTIMAL APPROACH: Hash Set (unordered_set) sequence starting check
// Time Complexity: O(N) average | Space Complexity: O(N)
int longestConsecutive_4_StandardOptimal_HashSet(vector<int>& nums) {
    if (nums.size() == 0) return 0;
    unordered_set<int> st;
    for (int i : nums) st.insert(i);

    int longest_seq = 0;
    for (int it : st) {
        // Only start counting if 'it' is the FIRST element of a potential sequence
        if (st.find(it - 1) == st.end()) {
            int current_num = it;
            int current_seq = 1;

            while (st.find(current_num + 1) != st.end()) {
                current_num += 1;
                current_seq += 1;
            }
            longest_seq = max(longest_seq, current_seq);
        }
    }
    return longest_seq;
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

   int ans = longestConsecutive_4_StandardOptimal_HashSet(vec);
   cout<<"Longest Consecutive Sequence Length : "<<ans<<endl;

   return 0;
}

/* 
  =============================================================================
  LONGEST CONSECUTIVE SEQUENCE: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. ABSOLUTE BRUTE FORCE APPROACH:
     - Idea            : For every element `x`, linearly search if `x + 1` exists in the array and keep extending sequence.
     - Time Complexity : O(N^2)
     - Space Complexity: O(1)

  2. BETTER APPROACH (Sorting):
     - Idea            : Sort array in O(N log N). Single pass tracking `current_seq` and skipping duplicates (`nums[i-1] == nums[i]`).
     - Time Complexity : O(N log N)
     - Space Complexity: O(1) auxiliary (or O(N) depending on sorting implementation)

  3. USER APPROACH (Ordered Set `std::set`):
     - Idea            : Insert elements into `std::set`. Traverses sorted unique elements while checking `pre_element + 1 == i`.
     - Time Complexity : O(N log N) (Inserting N elements into Self-Balancing BST costs O(N log N))
     - Space Complexity: O(N)

  4. STANDARD OPTIMAL APPROACH (Hash Set `std::unordered_set`):
     - Key Insight     : A sequence start element `x` MUST NOT have `x - 1` present in the set.
     - Process         : 
                         1. Insert all elements into `unordered_set` (O(N) time).
                         2. Loop through set. If `st.find(x - 1) == st.end()`, then `x` is a starting point.
                         3. Count sequence length using `while(st.find(x + 1) != st.end())`.
     - Time Complexity : O(N) average (Each element is visited at most twice across all loops)
     - Space Complexity: O(N) auxiliary space
  =============================================================================
*/