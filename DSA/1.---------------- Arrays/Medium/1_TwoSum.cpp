// Solves Two Sum using Brute Force, Hash Map, and Two-Pointer (Variety 1: Indices, Variety 2: Boolean Existence).
#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

// 1. BRUTE FORCE APPROACH: Check all pairs
// Time Complexity: O(N^2) | Space Complexity: O(1)
vector<int> TwoSum_BruteForce(const vector<int> &nums, int target)
{
    int len = nums.size();
    for (int i = 0; i < len; i++)
    {
        for (int j = i + 1; j < len; j++)
        {
            if (nums[i] + nums[j] == target)
                return {i, j};
        }
    }
    return {};
}

// 2. OPTIMAL APPROACH (Hash Map - Variety 1: Return Indices):
// Time Complexity: O(N) average | Space Complexity: O(N)
vector<int> TwoSum_HashMap(const vector<int> &nums, int target)
{
    unordered_map<int, int> mp;
    for (int i = 0; i < nums.size(); i++)
    {
        int rem = target - nums[i];
        if (mp.find(rem) != mp.end())
            return {mp[rem], i};
        mp[nums[i]] = i;
    }
    return {};
}

// 3. OPTIMAL APPROACH (Two-Pointer - Variety 2: Return Boolean Existence):
// Best when array is already sorted OR when only checking if a pair exists!
// Time Complexity: O(N log N) [due to sorting] | Space Complexity: O(1)
bool TwoSum_TwoPointer_Exists(vector<int> nums, int target)
{
    sort(nums.begin(), nums.end());
    int left = 0, right = nums.size() - 1;

    while (left < right)
    {
        int sum = nums[left] + nums[right];
        if (sum == target)
            return true;
        else if (sum < target)
            left++;
        else
            right--;
    }
    return false;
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

    cout << "Array : [";
    for (int i = 0; i < len; i++)
    {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n";

    // Testing Hash Map approach
    vector<int> result = TwoSum_HashMap(vec, target);
    if (!result.empty())
    {
        cout << "Indices adding to " << target << " : [" << result[0] << ", " << result[1] << "]\n";
    }
    else
    {
        cout << "No two elements add up to target.\n";
    }

    return 0;
}

/* 
  =============================================================================
  TWO SUM: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM VARIETIES:
     - Variety 1 (Return Indices) : Must preserve original index order. Hash Map is $O(N)$ Optimal.
     - Variety 2 (Return Yes/No)  : Sorting + Two-Pointer is $O(N \log N)$ time and $O(1)$ space.

  2. APPROACH COMPARISONS:
     - Brute Force  : $O(N^2)$ time, $O(1)$ space. Check every pair $(i, j)$ where $i \neq j$.
     - Hash Map     : $O(N)$ time, $O(N)$ space. Check if `target - nums[i]` exists in `unordered_map`.
     - Two-Pointer  : $O(N \log N)$ time, $O(1)$ space. Shrink window based on whether current sum is `<` or `>` target.

  3. C++ PREVENTING OVERLOADING CONFLICTS:
     - You cannot define multiple functions with identical names and identical parameter types in C++. Give distinct function names like `TwoSum_HashMap` or `TwoSum_TwoPointer`.
  =============================================================================
*/