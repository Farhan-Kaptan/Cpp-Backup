// Solves 3Sum (a + b + c = 0) using Brute Force O(N^3), Hash Set Better Approaches O(N^2), and Optimal Sorting + Two-Pointers O(N^2).
#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <unordered_set>
using namespace std;

// 1. ABSOLUTE BRUTE FORCE: Triple Loop + Vector Find Duplicate Guard
// Time Complexity: O(N^3 * log(3)) | Space Complexity: O(1) auxiliary space (excluding result)
vector<vector<int>> threeSum_1_BruteForce(vector<int>& nums) {
    int sum_2 = 0, sum_3 = 0;
    vector<vector<int>> ans;
    int n = nums.size();
    for(int i = 0; i < n; i++)
     for(int j = i + 1; j < n; j++)
     {
        sum_2 = nums[i] + nums[j];
        for(int k = j + 1; k < n; k++)
        {
            sum_3 = sum_2 + nums[k];
            if(sum_3 == 0)
            { 
             vector<int> temp={nums[i], nums[j], nums[k]};
             sort(temp.begin(), temp.end());
             if(find(ans.begin(), ans.end(), temp) == ans.end())
             ans.push_back(temp);
            }
        }
     }
    return ans;
}

// 2. BETTER APPROACH 1: Hash Set Lookup + Ordered Set Duplicate Guard
// Time Complexity: O(N^2 * log(number of unique triplets)) | Space Complexity: O(N) + O(unique triplets)
vector<vector<int>> threeSum_2_HashSet_OrderedSetGuard(vector<int>& nums) {
       set<vector<int>> ans_st;
       for(int i = 0; i < nums.size(); i++)
       {
        unordered_set<int> st;
        for(int j = i + 1; j < nums.size(); j++)
        {
            int need = -(nums[i] + nums[j]);
            if(st.contains(need))
            {
                vector<int> temp = {nums[i], nums[j], need};
                sort(temp.begin(), temp.end());
                ans_st.insert(temp);
            }
            st.insert(nums[j]);
        }
       }
       vector<vector<int>> ans;
       for(auto row : ans_st) ans.push_back(row);
       return ans;
}

// 3. BETTER APPROACH 2: Hash Set Lookup + Linear Search Duplicate Guard
// Time Complexity: O(N^2 * length of ans) | Space Complexity: O(N)
vector<vector<int>> threeSum_3_HashSet_LinearSearchGuard(vector<int>& nums) {
       vector<vector<int>> ans;
       for(int i = 0; i < nums.size(); i++)
       {
        unordered_set<int> st;
        for(int j = i + 1; j < nums.size(); j++)
        {
            int need = -(nums[i] + nums[j]);
            if(st.contains(need))
            {
                vector<int> temp = {nums[i], nums[j], need};
                sort(temp.begin(), temp.end());
                if(find(ans.begin(), ans.end(),temp) == ans.end()) ans.push_back(temp);
            }
            st.insert(nums[j]);
        }
       }
       return ans;
}

// 4. BETTER APPROACH 3: Sorted Array + Hash Set Lookup + Linear Search Guard
// Time Complexity: O(N log N + N^2 * length of ans) | Space Complexity: O(N)
vector<vector<int>> threeSum_4_Sorted_HashSet(vector<int>& nums) {
       vector<vector<int>> ans;
       sort(nums.begin(),nums.end());
       for(int i = 0; i < nums.size(); i++)
       {
        unordered_set<int> st;
        for(int j = i + 1; j < nums.size(); j++)
        { 
          int need = -(nums[i] + nums[j]);
          if(st.find(need) != st.end())
          {
            vector<int> temp = {nums[i], need, nums[j]};
            if(find(ans.begin(), ans.end(), temp) == ans.end())
             ans.push_back(temp);
          }
          st.insert(nums[j]);
        }
       }
       return ans;
}

// 5. STANDARD OPTIMAL APPROACH: Sorting + Two-Pointer Technique (No Hash Set Required)
// Time Complexity: O(N^2) | Space Complexity: O(1) auxiliary space (excluding result)
vector<vector<int>> threeSum_5_Optimal_TwoPointers(vector<int>& nums) {
     vector<vector<int>> ans;
     int n = nums.size();
     if (n < 3) return ans;

     sort(nums.begin(), nums.end());

     for(int i = 0; i < n; i++)
     {
        // Skip duplicate values for 'i'
        if(i > 0 && nums[i - 1] == nums[i]) continue;

        int j = i + 1, k = n - 1;
        while(j < k)
        {
            int sum = nums[i] + nums[j] + nums[k];
            if(sum == 0)
            {
                ans.push_back({nums[i], nums[j], nums[k]});
                j++;
                k--;

                // Skip duplicate values for 'j' and 'k'
                while(j < k && nums[j - 1] == nums[j]) j++;
                while(j < k && nums[k] == nums[k + 1]) k--;
            }
            else if(sum < 0)
            {
                j++;
            }
            else
            {
                k--;
            }
        }
     }
     return ans;   
}

void printResult(const string& approachName, const vector<vector<int>>& result) {
    cout << approachName << ":\n";
    if(result.empty()) {
        cout << "  No triplets found.\n";
        return;
    }
    for(const auto& triplet : result) {
        cout << "  [";
        for(size_t i = 0; i < triplet.size(); i++) {
            cout << triplet[i] << (i == triplet.size() - 1 ? "" : ", ");
        }
        cout << "]\n";
    }
}

int main() {
   vector<int> vec;
   int len;
   cout << "Enter the length of Array : ";
   cin >> len;
   if(len <= 0)
   {
     cout << "Invalid Array Size.";
     return 0;
   }
   cout << "Enter the elements of Array : ";
   for(int i = 0; i < len; i++)
   {
     int temp_var;
     cin >> temp_var;
     vec.push_back(temp_var);
   }

   cout << "\nInput Array : [";
   for(int i = 0; i < len; i++)
   {
       cout << vec[i] << (i == len - 1 ? "" : ", ");
   }
   cout << "]\n\n";

   // Each function receives a fresh copy of the vector since some mutate it
   vector<int> input1 = vec;
   vector<int> input2 = vec;
   vector<int> input3 = vec;
   vector<int> input4 = vec;
   vector<int> input5 = vec;

   printResult("1. Brute Force O(N^3)", threeSum_1_BruteForce(input1));
   printResult("2. HashSet + Ordered Set O(N^2 log K)", threeSum_2_HashSet_OrderedSetGuard(input2));
   printResult("3. HashSet + Linear Guard O(N^2 * ans_len)", threeSum_3_HashSet_LinearSearchGuard(input3));
   printResult("4. Sorted + HashSet O(N^2 * ans_len)", threeSum_4_Sorted_HashSet(input4));
   printResult("5. Optimal Two-Pointers O(N^2)", threeSum_5_Optimal_TwoPointers(input5));

   return 0;
}

/* 
  =============================================================================
  3SUM (a + b + c = 0): COMPLEXITY & REVISION NOTES
  =============================================================================

  1. BRUTE FORCE APPROACH:
     - Triple nested loops pick indices i, j, k.
     - Duplicate handling requires sorting individual triplets and linear searching the output vector.
     - Time Complexity: O(N^3 * log 3), Space Complexity: O(1) auxiliary.

  2. HASH SET APPROACHES (Better):
     - Fix element i, then use a hash set for j to check if -(nums[i] + nums[j]) exists.
     - Duplicate handling requires inserting into std::set<vector<int>> or find() checks.
     - Time Complexity: O(N^2 log K) or O(N^2 * ans_len), Space Complexity: O(N) auxiliary space.

  3. SORTING + TWO-POINTER APPROACH (Optimal):
     - Step 1: Sort array in non-decreasing order (O(N log N)).
     - Step 2: Fix i from 0 to N-1.
     - Step 3: Use Two-Pointers (j = i + 1, k = N - 1) to find target sum -nums[i].
     - Duplicate Prevention (Crucial):
        - For i: Skip if nums[i] == nums[i-1].
        - For j and k: Upon finding sum == 0, move BOTH pointers (j++, k--) and skip duplicate elements using while guards.
     - Early Optimization: If nums[i] > 0, break immediately (sum of three positive numbers cannot be 0).
     - Time Complexity: O(N log N + N^2) = O(N^2).
     - Space Complexity: O(1) auxiliary space (excluding result vector).
  =============================================================================
*/