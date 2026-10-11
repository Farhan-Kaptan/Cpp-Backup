// Solves Find the Smallest Divisor Given a Threshold (LeetCode 1283) using Binary Search on Answer Space [1, max(nums)].
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

// 1. USER APPROACH: Custom Ceiling Accumulator with Binary Search on Answer Space
// Time Complexity: O(N * log(max(nums))) | Space Complexity: O(1) auxiliary space
int Finding_Sum_User(vector<int> & nums, int div) {
    int sum = 0;
    for(int it : nums)
    {
        sum += ceil((double)it / div);
    }
    return sum;
}

int smallestDivisor_User(vector<int>& nums, int threshold) {
    int high = 0;
    for(int it : nums) 
        high = max(high, it);
        
    int low = 1, ans = 0;
    while(low <= high)
    {
        int mid = (low + high) / 2;
        int sum = Finding_Sum_User(nums, mid);
        if(sum <= threshold)
        {
            ans = mid;
            high = mid - 1;
        }
        else low = mid + 1;
    }
    return ans;
}

// 2. STANDARD OPTIMAL APPROACH: 64-Bit Accumulator, Branchless Ceil Division, Overflow-Safe BS
// Time Complexity: O(N * log(max(nums))) | Space Complexity: O(1) auxiliary space
bool isPossible(const vector<int>& nums, int div, int threshold) {
    long long sum = 0;
    for (int num : nums) {
        // Branchless ceiling division: ceil(a / b) = (a + b - 1) / b
        sum += (1LL * num + div - 1) / div;
        if (sum > threshold) return false; // Early exit optimization
    }
    return sum <= threshold;
}

int smallestDivisor_StandardOptimal(const vector<int>& nums, int threshold) {
    int low = 1;
    int high = *max_element(nums.begin(), nums.end());
    int ans = high;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (isPossible(nums, mid, threshold)) {
            ans = mid;
            high = mid - 1; // Try smaller divisor to minimize answer
        } else {
            low = mid + 1;  // Divisor too small, produces too large a sum
        }
    }

    return ans;
}

int main() {
    int n, threshold;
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

    cout << "Enter threshold: ";
    cin >> threshold;

    cout << "\nnums: [";
    for (int i = 0; i < n; i++) {
        cout << nums[i] << (i == n - 1 ? "" : ", ");
    }
    cout << "], threshold = " << threshold << "\n\n";

    int ans_user = smallestDivisor_User(nums, threshold);
    int ans_std  = smallestDivisor_StandardOptimal(nums, threshold);

    cout << "Smallest Divisor (User Approach)     : " << ans_user << "\n";
    cout << "Smallest Divisor (Standard Optimal)  : " << ans_std << "\n";

    return 0;
}

/* 
  =============================================================================
  SMALLEST DIVISOR GIVEN A THRESHOLD: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM DEFINITION:
     - Given an array of integers `nums` and an integer `threshold`, find the smallest
       divisor such that the sum of the division results (rounded up to nearest integer)
       is <= threshold.

  2. SEARCH SPACE & MONOTONICITY:
     - Minimum possible divisor: `low = 1` (cannot divide by 0; div=1 yields maximum possible sum).
     - Maximum possible divisor: `high = max(nums)` (any divisor >= max(nums) gives 1 for every element,
       yielding total sum = nums.size()).
     - Monotonicity: Larger divisor -> smaller sum. If divisor `D` satisfies `sum <= threshold`,
       any divisor `> D` will also satisfy it. Hence, binary search on the answer space applies directly.

  3. COMPLEXITY:
     - Time Complexity: O(N * log(max(nums))) — Search space is halved each step; validation takes O(N).
     - Space Complexity: O(1) auxiliary space.
  =============================================================================
*/