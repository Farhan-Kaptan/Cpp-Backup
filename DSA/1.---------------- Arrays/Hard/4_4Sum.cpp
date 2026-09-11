// Solves 4Sum (a + b + c + d = target) using Brute Force O(N^4), Hash Set O(N^3), and Sorting + Two-Pointers O(N^3).
#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <unordered_set>

using namespace std;

// 1. ABSOLUTE BRUTE FORCE APPROACH: 4-Nested Loops with Linear Vector Search Deduplication
// Time Complexity: O(N^4 * log(4)) | Space Complexity: O(1) auxiliary space (excluding result vector)
vector<vector<int>> FourSum_BruteForce(vector<int>& nums, int target)
{
    vector<vector<int>> ans;
    int n = nums.size();

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            for (int k = j + 1; k < n; k++)
            {
                for (int l = k + 1; l < n; l++)
                {
                    if ((long long)nums[i] + nums[j] + nums[k] + nums[l] == target)
                    {
                        vector<int> temp = {nums[i], nums[j], nums[k], nums[l]};
                        sort(temp.begin(), temp.end());
                        if (find(ans.begin(), ans.end(), temp) == ans.end())
                            ans.push_back(temp);
                    }
                }
            }
        }
    }
    return ans;
}

// 2. BETTER APPROACH: 3-Nested Loops + Hash Set Lookup + Ordered Set Deduplication
// Time Complexity: O(N^3 * log(unique quadruplets)) | Space Complexity: O(N) + O(unique quadruplets)
vector<vector<int>> FourSum_Better_HashSet(vector<int>& nums, int target)
{
    set<vector<int>> ans_st;
    int n = nums.size();

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            unordered_set<long long> st;
            for (int k = j + 1; k < n; k++)
            {
                long long need = (long long)target - ((long long)nums[i] + nums[j] + nums[k]);
                if (st.find(need) != st.end())
                {
                    vector<int> temp = {nums[i], nums[j], nums[k], (int)need};
                    sort(temp.begin(), temp.end());
                    ans_st.insert(temp);
                }
                st.insert(nums[k]);
            }
        }
    }
    vector<vector<int>> ans(ans_st.begin(), ans_st.end());
    return ans;
}

// 3. STANDARD OPTIMAL APPROACH: Sorting + Two Fixed Pointers + Two Moving Pointers
// Time Complexity: O(N^3) | Space Complexity: O(1) auxiliary space (excluding result vector)
vector<vector<int>> FourSum_Optimal_TwoPointers(vector<int>& nums, int target)
{
    vector<vector<int>> ans;
    int n = nums.size();
    if (n < 4)
        return ans;

    sort(nums.begin(), nums.end());

    for (int i = 0; i < n - 3; i++)
    {
        // Skip duplicate values for 'i'
        if (i > 0 && nums[i - 1] == nums[i])
            continue;

        for (int j = i + 1; j < n - 2; j++)
        {
            // Skip duplicate values for 'j'
            if (j > i + 1 && nums[j - 1] == nums[j])
                continue;

            int k = j + 1, l = n - 1;
            while (k < l)
            {
                long long sum = (long long)nums[i] + nums[j] + nums[k] + nums[l];

                if (sum == target)
                {
                    ans.push_back({nums[i], nums[j], nums[k], nums[l]});
                    k++;
                    l--;

                    // Skip duplicate values for both 'k' and 'l'
                    while (k < l && nums[k - 1] == nums[k])
                        k++;
                    while (k < l && nums[l] == nums[l + 1])
                        l--;
                }
                else if (sum < target)
                {
                    k++;
                }
                else
                {
                    l--;
                }
            }
        }
    }
    return ans;
}

int main()
{
    vector<int> vec;
    int len, target;

    cout << "Enter the length of Array : ";
    cin >> len;

    if (len <= 0)
    {
        cout << "Invalid Array Size.\n";
        return 0;
    }

    cout << "Enter the elements of Array : ";
    for (int i = 0; i < len; i++)
    {
        int temp_var;
        cin >> temp_var;
        vec.push_back(temp_var);
    }

    cout << "Enter target sum : ";
    cin >> target;

    cout << "\nArray : [";
    for (int i = 0; i < len; i++)
    {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n\n";

    vector<vector<int>> result = FourSum_Optimal_TwoPointers(vec, target);

    cout << "Quadruplets summing to " << target << " (Optimal Two-Pointer):\n";
    if (!result.empty())
    {
        for (const auto& quad : result)
        {
            cout << "  [" << quad[0] << ", " << quad[1] << ", " << quad[2] << ", " << quad[3] << "]\n";
        }
    }
    else
    {
        cout << "  No quadruplets found.\n";
    }

    return 0;
}

/* 
  =============================================================================
  4SUM (a + b + c + d = target): COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM SUMMARY:
     - Find all unique quadruplets [nums[a], nums[b], nums[c], nums[d]] such that
       nums[a] + nums[b] + nums[c] + nums[d] == target, where all indices are distinct.
     - The output list must not contain duplicate quadruplets.

  2. APPROACH COMPARISONS:
     - Brute Force  : O(N^4) time, O(1) auxiliary space. Check every combination using 4 nested loops.
     - Hash Set     : O(N^3 log K) time, O(N) auxiliary space. Fix 3 elements, look up 4th in an unordered set, deduplicate with an ordered set.
     - Two-Pointers : O(N^3) time, O(1) auxiliary space. Fix 2 elements (i, j) with loops, and slide two pointers (k, l) to match target.

  3. CRITICAL OVERFLOW GUARD:
     - When summing 4 integers near INT_MAX or INT_MIN, sum can exceed 32-bit limits.
     - Cast the first term to (long long) before addition to ensure the entire operation is evaluated in 64-bit precision.

  4. DUPLICATE HANDLING IN TWO-POINTERS:
     - First Pointer (i)  : if (i > 0 && nums[i - 1] == nums[i]) continue;
     - Second Pointer (j) : if (j > i + 1 && nums[j - 1] == nums[j]) continue;
     - Third & Fourth (k, l): Upon match, move both pointers and skip duplicate consecutive elements with while loops.
  =============================================================================
*/