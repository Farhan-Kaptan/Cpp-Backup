//Same lower bound solution

// Solves Search Insert Position (LeetCode 35) using User Binary Search O(log N) and Standard Lower Bound Pattern O(log N).
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


// 2. STANDARD OPTIMAL APPROACH: Standard Lower Bound Binary Search Pattern
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int searchInsert_StandardOptimal(const vector<int>& nums, int target) {
    int low = 0, high = nums.size() - 1;
    int ans = nums.size();

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (nums[mid] >= target) {
            ans = mid;      // mid is a candidate insert position
            high = mid - 1; // look for an even smaller index in left half
        } else {
            low = mid + 1;  // insert position must be in right half
        }
    }
    return ans;
}

// 3. STANDARD STL APPROACH: Built-in std::lower_bound
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int searchInsert_STL(const vector<int>& nums, int target) {
    return lower_bound(nums.begin(), nums.end(), target) - nums.begin();
}

int main() {
    vector<int> vec;
    int len, target;

    cout << "Enter the length of Array : ";
    cin >> len;

    if (len <= 0) {
        cout << "Invalid Array Size.\n";
        return 0;
    }

    cout << "Enter the elements of Sorted Array : ";
    for (int i = 0; i < len; i++) {
        int temp_var;
        cin >> temp_var;
        vec.push_back(temp_var);
    }

    cout << "Enter target value : ";
    cin >> target;

    cout << "\nArray : [";
    for (int i = 0; i < len; i++) {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n\n";

    int ans_optimal = searchInsert_StandardOptimal(vec, target);
    int ans_stl = searchInsert_STL(vec, target);

    cout << "Search Insert Position (Standard Optimal) : " << ans_optimal << "\n";
    cout << "Search Insert Position (STL Approach)     : " << ans_stl << "\n";

    return 0;
}

/* 
  =============================================================================
  SEARCH INSERT POSITION: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM SUMMARY:
     - Given a sorted array of distinct integers and a target value, return the index
       if the target is found.
     - If not found, return the index where it would be if it were inserted in order.

  2. EQUIVALENCE TO LOWER BOUND:
     - The target insert position is mathematically identical to finding the smallest
       index `i` where `nums[i] >= target` (Lower Bound).
     - If target exists: returns its index.
     - If target does not exist: returns the index of the first element greater than target.
     - If target is greater than all elements: returns `nums.size()`.

  3. BOUNDARY & TERMINATION GUARD:
     - Using `high = mid - 1` along with `low <= high` ensures the loop always makes
       progress and terminates cleanly without edge-case infinite loops.

  4. COMPLEXITY:
     - Time Complexity: O(log N) — Divides search space in half at each step.
     - Space Complexity: O(1) auxiliary space.
  =============================================================================
*/