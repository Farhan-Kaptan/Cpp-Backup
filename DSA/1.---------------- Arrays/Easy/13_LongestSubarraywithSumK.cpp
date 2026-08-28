// Finds the length of the longest subarray with sum K using Brute Force, Prefix Sum Map, and Sliding Window.
#include <iostream>
#include <vector>
#include <map>
#include <unordered_map>
#include <algorithm>

using namespace std;

// 1. BRUTE FORCE APPROACH 1: Generate all subarrays and break early if sum exceeds K
// Time Complexity: O(N^2) | Space Complexity: O(1)
int LongestSubarray_BruteForce_1(const vector<int> &nums, int k)
{
    int array_len = nums.size();
    int max_len = 0;
    for (int i = 0; i < array_len; i++)
    {
        int sum = 0;
        for (int j = i; j < array_len; j++)
        {
            sum += nums[j];
            if (sum == k)
            {
                max_len = max(max_len, j - i + 1);
            }
        }
    }
    return max_len;
}

// 2. BRUTE FORCE APPROACH 2: Standard nested loop for all contiguous subarrays
// Time Complexity: O(N^2) | Space Complexity: O(1)
int LongestSubarray_BruteForce_2(const vector<int> &nums, int k)
{
    int len = nums.size();
    int max_len = 0;
    for (int i = 0; i < len; i++)
    {
        int sum = 0;
        for (int j = i; j < len; j++)
        {
            sum += nums[j];
            if (sum == k)
                max_len = max(max_len, j - i + 1);
        }
    }
    return max_len;
}

// 3. BETTER / OPTIMAL FOR ALL INTEGERS (Prefix Sum + Hash Map):
// Works for POSITIVES, ZEROES, AND NEGATIVES!
// Time Complexity: O(N) using unordered_map | Space Complexity: O(N)
int LongestSubarray_PrefixSumMap(const vector<int> &nums, int k)
{
    int len = nums.size();
    long long sum = 0;
    int max_len = 0;
    unordered_map<long long, int> mp;

    for (int i = 0; i < len; i++)
    {
        sum += nums[i];

        if (sum == k)
            max_len = max(max_len, i + 1);

        long long need = sum - k;
        if (mp.find(need) != mp.end())
            max_len = max(max_len, i - mp[need]);

        // Store first occurrence of running sum only (Crucial for 0 and negative values)
        if (mp.find(sum) == mp.end())
            mp[sum] = i;
    }
    return max_len;
}

// 4. OPTIMAL FOR NON-NEGATIVES ONLY (Two-Pointer / Sliding Window):
// Optimal when array contains strictly values >= 0
// Time Complexity: O(N) | Space Complexity: O(1)
int LongestSubarray_SlidingWindow(const vector<int> &nums, int k)
{
    int len = nums.size();
    long long sum = 0;
    int max_len = 0;
    int left = 0, right = 0;

    while (right < len)
    {
        sum += nums[right];

        // Shrink window from left until sum <= k
        while (left <= right && sum > k)
        {
            sum -= nums[left];
            left++;
        }

        if (sum == k)
        {
            max_len = max(max_len, right - left + 1);
        }

        right++;
    }
    return max_len;
}

int main()
{
    vector<int> vec;
    int len, k;

    cout << "Enter the length of Array : ";
    cin >> len;

    if (len <= 0)
    {
        cout << "Invalid Array Size.";
        return 0;
    }

    cout << "Enter the elements of Array : ";
    for (int i = 0; i < len; i++)
    {
        int temp_var;
        cin >> temp_var;
        vec.push_back(temp_var);
    }

    cout << "Enter Target Sum K : ";
    cin >> k;

    cout << "Array : [";
    for (int i = 0; i < len; i++)
    {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n";

    int result = LongestSubarray_PrefixSumMap(vec, k);
    cout << "Length of Longest Subarray with sum " << k << " : " << result << "\n";

    return 0;
}

/* 
  =============================================================================
  LONGEST SUBARRAY WITH SUM K: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. BRUTE FORCE APPROACH (Nested Loops):
     - Idea            : Calculate running sum for every possible subarray starting at index `i` and ending at `j`[cite: 6].
     - Time Complexity : O(N^2)
     - Space Complexity: O(1)

  2. PREFIX SUM + HASH MAP (Universal Solution):
     - Idea            : Track running prefix sum[cite: 6]. If `sum - k` exists in map at index `j`, subarray from `j + 1` to `i` equals `k`[cite: 6].
     - Time Complexity : O(N) with `unordered_map` [O(N log N) with `std::map`][cite: 6].
     - Space Complexity: O(N) auxiliary space[cite: 6].
     - Edge Case Guard : Only store `mp[sum] = i` if `sum` is NOT in map to preserve the leftmost index[cite: 6]. Handles negatives and zeroes.

  3. TWO-POINTER SLIDING WINDOW (Optimal for Non-Negatives):
     - Idea            : Expand `right` pointer to increase sum; shrink `left` pointer using a `while` loop if sum exceeds `k`.
     - Time Complexity : O(N) [Each pointer moves at most N times]
     - Space Complexity: O(1) auxiliary space.
     - Limitation      : Fails when array contains negative numbers because shrinking `left` can increase the window sum.
  =============================================================================
*/