// Solves Split Array Largest Sum (LeetCode 410) / Painter's Partition / Book Allocation
// using Binary Search on Answer Space [max(nums), sum(nums)].
#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

// 1. USER APPROACH: Pre-addition Greedy Validator + Binary Search
// Time Complexity: O(N * log(sum - max)) | Space Complexity: O(1) auxiliary space
bool Subarrays_Possible_User(vector<int> & nums, long long max_sum, int k) {
    long long sum = 0;
    int cnt = 1;
    for(int i : nums)
    {
        if(sum + i <= max_sum) sum += i;
        else
        {
            cnt++;
            sum = i;
        }
        if(cnt > k) return false;
    }
    return true;
}

int splitArray_User(vector<int>& nums, int k) {
    long long low = 0;
    int ans = 0;
    long long high = accumulate(nums.begin(), nums.end(), 0LL); // 0LL ensures 64-bit summation
    for(long long it: nums) low = max(low, it);

    while(low <= high)
    {
        long long mid = low + (high - low) / 2;
        if(Subarrays_Possible_User(nums, mid, k)) 
        {
            ans = mid;
            high = mid - 1;
        }
        else low = mid + 1;
    }
    return ans;
}

// 2. STANDARD OPTIMAL CLEAN FORMAT:
// Identical logic, returning directly without an extra 'ans' variable.
bool canSplit(const vector<int>& nums, long long max_sum_allowed, int k) {
    int partitions = 1;
    long long current_sum = 0;

    for (int x : nums) {
        if (current_sum + x <= max_sum_allowed) {
            current_sum += x;
        } else {
            partitions++;
            current_sum = x;
            if (partitions > k) return false;
        }
    }
    return true;
}

int splitArray_Standard(const vector<int>& nums, int k) {
    long long low = *max_element(nums.begin(), nums.end());
    long long high = accumulate(nums.begin(), nums.end(), 0LL);

    while (low <= high) {
        long long mid = low + (high - low) / 2;

        if (canSplit(nums, mid, k)) {
            high = mid - 1; // Try minimizing the maximum subarray sum
        } else {
            low = mid + 1;  // Allowed max is too small, cannot partition in <= k parts
        }
    }
    return low; // When loop ends, low points to the minimal valid max subarray sum
}

int main() {
    int n, k;
    cout << "Enter array length: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid length.\n";
        return 0;
    }

    vector<int> nums(n);
    cout << "Enter elements: ";
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    cout << "Enter number of splits k: ";
    cin >> k;

    cout << "\nnums: [";
    for (int i = 0; i < n; i++) {
        cout << nums[i] << (i == n - 1 ? "" : ", ");
    }
    cout << "], k = " << k << "\n\n";

    int ans_user = splitArray_User(nums, k);
    int ans_std  = splitArray_Standard(nums, k);

    cout << "Split Array Largest Sum (User)     : " << ans_user << "\n";
    cout << "Split Array Largest Sum (Standard) : " << ans_std  << "\n";

    return 0;
}

/* 
  =============================================================================
  SPLIT ARRAY / BOOK ALLOCATION / PAINTER'S PARTITION: REVISION NOTES
  =============================================================================

  1. THE THREE-IN-ONE EQUIVALENCE:
     These three classic problems share the EXACT same logic:
     - Book Allocation: Allocate contiguous books to 'm' students minimizing max pages.
     - Painter's Partition: Contiguous boards painted by 'k' painters minimizing max time.
     - Split Array Largest Sum: Split into 'k' contiguous subarrays minimizing largest sum.

  2. SEARCH SPACE:
     - low  = max(nums)  (Each element must be placed in some subarray; no subarray can be smaller than max(nums))
     - high = sum(nums)  (One single subarray containing all elements)

  3. ACCUMULATE TRAP:
     - Always use `accumulate(begin, end, 0LL)`. The default `0` forces 32-bit arithmetic,
       which can silently overflow on LeetCode constraints where sum > 2 * 10^9.

  4. COMPLEXITY:
     - Time Complexity: O(N * log(sum(nums) - max(nums)))
     - Space Complexity: O(1) auxiliary space.
  =============================================================================
*/