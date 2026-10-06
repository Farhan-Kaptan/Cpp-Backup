// Solves Single Element in a Sorted Array (LeetCode 540) using Boundary-Guarded Binary Search.
#include <iostream>
#include <vector>

using namespace std;

// USER OPTIMAL APPROACH: Boundary-Guarded Binary Search with Explicit Parity Checks
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int singleNonDuplicate(vector<int>& nums) {
    int n = nums.size();
    if (n == 1 || nums[0] != nums[1]) return nums[0];
    if (nums[n - 2] != nums[n - 1]) return nums[n - 1];
    int low = 1, high = n - 2;
    while (low <= high)
    {
        int mid = (low + high) / 2;
        if (nums[mid - 1] != nums[mid] && nums[mid] != nums[mid + 1])
            return nums[mid];
        if ((mid % 2 == 0 && nums[mid] == nums[mid + 1]) || (mid % 2 == 1 && nums[mid - 1] == nums[mid]))
            low = mid + 1;
        else 
            high = mid - 1;
    }
    return -1;
}

int main() {
    vector<int> vec;
    int len;

    cout << "Enter the length of Array (odd length) : ";
    cin >> len;

    if (len <= 0 || len % 2 == 0) {
        cout << "Invalid Array Size. Length must be a positive odd integer.\n";
        return 0;
    }

    cout << "Enter the elements of Sorted Array : ";
    for (int i = 0; i < len; i++) {
        int temp_var;
        cin >> temp_var;
        vec.push_back(temp_var);
    }

    cout << "\nArray : [";
    for (int i = 0; i < len; i++) {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n\n";

    int ans = singleNonDuplicate(vec);
    cout << "Single Element : " << ans << "\n";

    return 0;
}

/* 
  =============================================================================
  SINGLE ELEMENT IN A SORTED ARRAY: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM SUMMARY:
     - Given a sorted array where every element appears exactly twice, except for one
       element which appears exactly once.
     - Return the single non-duplicate element.

  2. INDEX PARITY PATTERN:
     - Left of the single element:
         Pairs start at EVEN indices and end at ODD indices: (0, 1), (2, 3), (4, 5)...
     - Right of the single element:
         Pairs start at ODD indices and end at EVEN indices: (odd, even) due to the single-element displacement.
     - The single element is located at the first index where this (even, odd) pattern breaks.

  3. BOUNDARY ELIMINATION:
     - Checking indices `0` and `n - 1` upfront safely bounds the search range to `[1, n - 2]`.
     - This guarantees `mid - 1` and `mid + 1` never result in an out-of-bounds index access.

  4. COMPLEXITY:
     - Time Complexity: O(log N) — Eliminates half of the remaining elements at each step.
     - Space Complexity: O(1) auxiliary space.
  =============================================================================
*/