// Solves Upper Bound (First index where nums[mid] > x) using Binary Search O(log N) and STL upper_bound O(log N).
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 1. OPTIMAL APPROACH: Iterative Binary Search for Upper Bound
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int upperBound(const vector<int>& nums, int x) {
    int low = 0, high = (int)nums.size() - 1;
    int index = nums.size();

    while (low <= high) {
        // Prevents signed integer overflow when (low + high) exceeds INT_MAX
        int mid = low + (high - low) / 2;

        if (nums[mid] > x) {
            index = mid;
            high = mid - 1; // Look for smaller valid index in left half
        } else {
            low = mid + 1;  // Look in right half
        }
    }
    return index;
}

// 2. STANDARD STL APPROACH: Built-in std::upper_bound
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int upperBound_STL(const vector<int>& nums, int x) {
    auto it = upper_bound(nums.begin(), nums.end(), x);
    return it - nums.begin();
}

int main() {
    vector<int> vec;
    int len, x;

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

    cout << "Enter target value (x) : ";
    cin >> x;

    cout << "\nArray : [";
    for (int i = 0; i < len; i++) {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n\n";

    int ans_bs = upperBound(vec, x);
    int ans_stl = upperBound_STL(vec, x);

    cout << "Upper Bound index (Binary Search) : " << ans_bs << "\n";
    cout << "Upper Bound index (STL Approach)   : " << ans_stl << "\n";

    return 0;
}

/* 
  =============================================================================
  UPPER BOUND: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. DEFINITION:
     - The Upper Bound of `x` is the smallest index `i` such that `nums[i] > x`.
     - Contrast with Lower Bound:
         - Lower Bound : smallest index where nums[i] >= x.
         - Upper Bound : smallest index where nums[i] > x.
     - If all elements in the array are less than or equal to `x`, the upper bound
       is equal to `nums.size()` (n).

  2. SEARCH SPACE REDUCTION:
     - If `nums[mid] > x`: `mid` satisfies the strictly greater condition.
       Record `index = mid` and search the left half (`high = mid - 1`) to see if an
       earlier element also satisfies it.
     - If `nums[mid] <= x`: `mid` and all elements to its left cannot satisfy the condition.
       Discard the left half (`low = mid + 1`).

  3. COMPLEXITY:
     - Time Complexity: O(log N) — Search range halves each iteration.
     - Space Complexity: O(1) auxiliary space.

  4. C++ STL EQUIVALENT:
     - `upper_bound(nums.begin(), nums.end(), x) - nums.begin()`
  =============================================================================
*/