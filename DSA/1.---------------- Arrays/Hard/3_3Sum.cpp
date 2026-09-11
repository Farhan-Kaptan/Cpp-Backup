// Solves 3Sum (a + b + c = 0) using Brute Force O(N^3), Hash Set Variations O(N^2), User's LeetCode-Accepted Two-Pointer O(N^2), and Standard Textbook Optimal Two-Pointer O(N^2).
#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <unordered_set>

using namespace std;

// 1. ABSOLUTE BRUTE FORCE APPROACH: Triple nested loops with linear vector deduplication
// Time Complexity: O(N^3 * log(3)) | Space Complexity: O(1) auxiliary space (excluding return vector)
vector<vector<int>> ThreeSum_BruteForce(vector<int>& nums)
{
    int sum_2 = 0, sum_3 = 0;
    vector<vector<int>> ans;
    int n = nums.size();

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            sum_2 = nums[i] + nums[j];
            for (int k = j + 1; k < n; k++)
            {
                sum_3 = sum_2 + nums[k];
                if (sum_3 == 0)
                {
                    vector<int> temp = {nums[i], nums[j], nums[k]};
                    sort(temp.begin(), temp.end());
                    if (find(ans.begin(), ans.end(), temp) == ans.end())
                        ans.push_back(temp);
                }
            }
        }
    }
    return ans;
}

// 2. BETTER APPROACH (Variety 1): Hash Set lookup with Ordered Set for automatic deduplication
// Time Complexity: O(N^2 * log(unique triplets)) | Space Complexity: O(N) + O(unique triplets)
vector<vector<int>> ThreeSum_HashSet_OrderedSetGuard(vector<int>& nums)
{
    set<vector<int>> ans_st;
    int n = nums.size();

    for (int i = 0; i < n; i++)
    {
        unordered_set<int> st;
        for (int j = i + 1; j < n; j++)
        {
            int need = -(nums[i] + nums[j]);
            if (st.contains(need))
            {
                vector<int> temp = {nums[i], nums[j], need};
                sort(temp.begin(), temp.end());
                ans_st.insert(temp);
            }
            st.insert(nums[j]);
        }
    }

    vector<vector<int>> ans;
    for (const auto& row : ans_st)
        ans.push_back(row);

    return ans;
}

// 3. BETTER APPROACH (Variety 2): Hash Set lookup with std::find linear scan deduplication
// Time Complexity: O(N^2 * length of ans) | Space Complexity: O(N) auxiliary space
vector<vector<int>> ThreeSum_HashSet_LinearFindGuard(vector<int>& nums)
{
    vector<vector<int>> ans;
    int n = nums.size();

    for (int i = 0; i < n; i++)
    {
        unordered_set<int> st;
        for (int j = i + 1; j < n; j++)
        {
            int need = -(nums[i] + nums[j]);
            if (st.contains(need))
            {
                vector<int> temp = {nums[i], nums[j], need};
                sort(temp.begin(), temp.end());
                if (find(ans.begin(), ans.end(), temp) == ans.end())
                    ans.push_back(temp);
            }
            st.insert(nums[j]);
        }
    }
    return ans;
}

// 4. BETTER APPROACH (Variety 3): Pre-sorting array + Hash Set lookup + std::find guard
// Time Complexity: O(N log N + N^2 * length of ans) | Space Complexity: O(N) auxiliary space
vector<vector<int>> ThreeSum_Sorted_HashSet(vector<int>& nums)
{
    vector<vector<int>> ans;
    sort(nums.begin(), nums.end());
    int n = nums.size();

    for (int i = 0; i < n; i++)
    {
        unordered_set<int> st;
        for (int j = i + 1; j < n; j++)
        {
            int need = -(nums[i] + nums[j]);
            if (st.find(need) != st.end())
            {
                vector<int> temp = {nums[i], need, nums[j]};
                if (find(ans.begin(), ans.end(), temp) == ans.end())
                    ans.push_back(temp);
            }
            st.insert(nums[j]);
        }
    }
    return ans;
}

// 5. USER OPTIMAL APPROACH (LeetCode-Accepted): Sorted Array + Two-Pointers (Single Pointer Step upon Match)
// Time Complexity: O(N^2) | Space Complexity: O(1) auxiliary space (excluding return vector)
vector<vector<int>> ThreeSum_User_TwoPointers(vector<int>& nums)
{
    vector<vector<int>> ans;
    sort(nums.begin(), nums.end());
    int n = nums.size();

    for (int i = 0; i <= n - 3; i++)
    {
        if (i > 0 && nums[i - 1] == nums[i])
            continue;

        int j = i + 1, k = n - 1;
        while (j < k)
        {
            int sum = nums[i] + nums[j] + nums[k];
            if (sum <= 0)
            {
                if (sum == 0)
                    ans.push_back({nums[i], nums[j], nums[k]});

                j++;
                while (j < k && nums[j - 1] == nums[j])
                    j++;
            }
            else
            {
                k--;
                while (j < k && nums[k] == nums[k + 1])
                    k--;
            }
        }
    }
    return ans;
}

// 6. STANDARD TEXTBOOK OPTIMAL: Sorted Array + Two-Pointers (Simultaneous Inward Pointer Shift on Match)
// Time Complexity: O(N^2) | Space Complexity: O(1) auxiliary space (excluding return vector)
vector<vector<int>> ThreeSum_StandardOptimal_TwoPointers(vector<int>& nums)
{
    vector<vector<int>> ans;
    int n = nums.size();
    if (n < 3)
        return ans;

    sort(nums.begin(), nums.end());

    for (int i = 0; i < n - 2; i++)
    {
        // Early stop: Since array is sorted, if smallest number is > 0, sum cannot equal 0
        if (nums[i] > 0)
            break;

        // Skip duplicate values for 'i'
        if (i > 0 && nums[i - 1] == nums[i])
            continue;

        int j = i + 1, k = n - 1;
        while (j < k)
        {
            int sum = nums[i] + nums[j] + nums[k];

            if (sum == 0)
            {
                ans.push_back({nums[i], nums[j], nums[k]});
                j++;
                k--;

                // Skip duplicate values for both 'j' and 'k'
                while (j < k && nums[j - 1] == nums[j])
                    j++;
                while (j < k && nums[k] == nums[k + 1])
                    k--;
            }
            else if (sum < 0)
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

int main()
{
    vector<int> vec;
    int len;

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

    cout << "Array : [";
    for (int i = 0; i < len; i++)
    {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n\n";

    // Testing User LeetCode-Accepted Two-Pointer approach
    vector<int> user_test_vec = vec;
    vector<vector<int>> user_result = ThreeSum_User_TwoPointers(user_test_vec);

    cout << "Triplets summing to 0 (User Two-Pointer Approach):\n";
    if (!user_result.empty())
    {
        for (const auto& triplet : user_result)
        {
            cout << "  [" << triplet[0] << ", " << triplet[1] << ", " << triplet[2] << "]\n";
        }
    }
    else
    {
        cout << "  No triplets found.\n";
    }

    return 0;
}

/* 
  =============================================================================
  3SUM (a + b + c = 0): COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM SUMMARY:
     - Given an integer array nums, return all the triplets [nums[i], nums[j], nums[k]]
       such that i != j, i != k, and j != k, and nums[i] + nums[j] + nums[k] == 0[cite: 4, 5].
     - Notice that the solution set must NOT contain duplicate triplets[cite: 4, 5].

  2. APPROACH COMPARISONS:
     - Brute Force       : O(N^3) time, O(1) space[cite: 4]. Triple loops generate all combinations, sorting triplets and checking output vector via std::find[cite: 4, 5].
     - HashSet (Variety 1): O(N^2 log K) time, O(N) space[cite: 4]. Fixes index i, stores visited elements in unordered_set, inserts sorted triplets into std::set[cite: 4, 5].
     - HashSet (Variety 2): O(N^2 * K) time, O(N) space[cite: 4]. Replaces std::set with std::find on the vector, leading to worse performance as output size grows[cite: 4, 5].
     - User Two-Pointer  : O(N^2) time, O(1) space[cite: 4]. Sorts array, fixes i, moves j forward when sum <= 0 and shifts k on next check[cite: 4, 5].
     - Standard Optimal  : O(N^2) time, O(1) space[cite: 4]. Sorts array, fixes i, and shifts BOTH j++ and k-- simultaneously when sum == 0 while skipping duplicates.

  3. DUPLICATE HANDLING IN TWO-POINTERS:
     - Outer Loop (i)    : Skip identical adjacent values using `if (i > 0 && nums[i - 1] == nums[i]) continue;`[cite: 4, 5].
     - Inner Loop (j, k) : When a matching triplet is recorded, advance pointers past consecutive identical numbers using while loops[cite: 4, 5].
  =============================================================================
*/