// Solves Majority Element II (> N/3 frequency) using Brute Force O(N^2), Frequency Map (Two-Pass & Single-Pass), and Extended Boyer-Moore Voting.
#include <iostream>
#include <vector>
#include <unordered_map>
#include <climits>
using namespace std;

// 1. ABSOLUTE BRUTE FORCE APPROACH: Nested Loop Count
// Time Complexity: O(N^2) | Space Complexity: O(1) auxiliary space
vector<int> majorityElement_1_BruteForce(vector<int>& nums) {
    vector<int> major_ele;
    int n = nums.size();

    for (int i = 0; i < n; i++) {
        // Avoid re-counting elements already added to output
        bool already_added = false;
        for (int k = 0; k < major_ele.size(); k++) {
            if (major_ele[k] == nums[i]) {
                already_added = true;
                break;
            }
        }
        if (already_added) continue;

        // Count frequency of nums[i] in entire array
        int count = 0;
        for (int j = 0; j < n; j++) {
            if (nums[j] == nums[i]) {
                count++;
            }
        }

        // Check if frequency strictly exceeds N / 3
        if (count > n / 3) {
            major_ele.push_back(nums[i]);
        }

        // At most 2 elements can have frequency > N / 3
        if (major_ele.size() == 2) break;
    }

    return major_ele;
}

// 2. BETTER APPROACH 1: Frequency Map (Two-Pass)
// Time Complexity: O(N) Average | Space Complexity: O(N) auxiliary space
vector<int> majorityElement_2_Map_TwoPass(vector<int>& nums) {
    vector<int> majority_ele;
    unordered_map<int,int> hashmp;
    for(int i=0;i<nums.size();i++)
    {
     hashmp[nums[i]]++; // Increment frequency count
    }
    for(auto it: hashmp)
    {
     if(it.second>nums.size()/3) majority_ele.push_back(it.first);
    }
    return majority_ele;
}

// 3. BETTER APPROACH 2: Frequency Map with Early Push (Single-Pass Insertion)
// Time Complexity: O(N) Average | Space Complexity: O(N) auxiliary space
vector<int> majorityElement_3_Map_SinglePass(vector<int>& nums) {
    vector<int> major_ele;
    unordered_map<int, int> hash_mp;
    for(int i = 0; i < nums.size(); i++)
    {
        hash_mp[nums[i]]++;
        // Pushes element exactly when threshold is hit to prevent duplicate entries
        if(hash_mp[nums[i]] == (nums.size()/3) + 1) major_ele.push_back(nums[i]);
    }
    return major_ele;
}

// 4. STANDARD OPTIMAL APPROACH: Extended Boyer-Moore Voting Algorithm
// Time Complexity: O(N) | Space Complexity: O(1) auxiliary space
vector<int> majorityElement_4_Optimal_BoyerMoore(vector<int>& nums) {
    vector<int> major_ele;
    int ele_1 = INT_MIN, ele_2 = INT_MIN;
    int cnt_1 = 0, cnt_2 = 0;

    // Pass 1: Find potential candidates for > N/3 majority
    for(int i = 0; i < nums.size(); i++)
    {
        if(nums[i] == ele_1) cnt_1++;
        else if(nums[i] == ele_2) cnt_2++;
        else if(cnt_1 == 0) ele_1 = nums[i], cnt_1 = 1;
        else if(cnt_2 == 0) ele_2 = nums[i], cnt_2 = 1;
        else cnt_1--, cnt_2--;            
    }

    // Pass 2: Manual frequency verification for found candidates
    cnt_1 = 0, cnt_2 = 0;
    for(int i = 0; i < nums.size(); i++) {
        if(nums[i] == ele_1) cnt_1++;
        else if(nums[i] == ele_2) cnt_2++;
    }

    int threshold = nums.size() / 3;
    if(cnt_1 > threshold) major_ele.push_back(ele_1);
    if(cnt_2 > threshold) major_ele.push_back(ele_2);

    return major_ele;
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
  MAJORITY ELEMENT II (> N/3): COMPLEXITY & REVISION NOTES
  =============================================================================

  1. ABSOLUTE BRUTE FORCE APPROACH:
     - Outer Loop: Iterates over each element $nums[i]$.
     - Inner Loop: Counts total occurrences of $nums[i]$ across the array ($O(N)$ per element).
     - Duplicate Guard: Skip processing elements already present in `major_ele`.
     - Complexity: Time $O(N^2)$, Space $O(1)$ auxiliary space.

  2. FREQUENCY MAP APPROACHES:
     - Two-Pass: Populates map frequencies first, then iterates map keys ($O(N)$ time, $O(N)$ space).
     - Single-Pass: Pushes to result vector right when `count == (N/3) + 1` to avoid duplicates without iterating map.

  3. EXTENDED BOYER-MOORE VOTING (Optimal):
     - Cancel Triads: Decrements counters only on 3rd distinct element (`cnt_1--`, `cnt_2--`).
     - Verification Pass: Second linear pass is strictly required to verify candidate frequency exceeds $N/3$.
     - Complexity: Time $O(N)$, Space $O(1)$ auxiliary space.
  =============================================================================
*/