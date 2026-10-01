// Solves Search in Rotated Sorted Array II (LeetCode 81 - With Duplicates) using Binary Search with Boundary Trimming.
#include <iostream>
#include <vector>

using namespace std;

// 1. USER APPROACH: Binary Search with Single-End Duplicate Trimming
// Time Complexity: O(log N) average, O(N) worst case | Space Complexity: O(1) auxiliary space
bool search_User(vector<int>& nums, int target) {
        int low = 0, high = nums.size() - 1;
        while(low <= high)
        {
            int mid = high - (high - low) / 2;
            if (nums[mid] == target) return true;

            if(nums[low] == nums[mid] && nums[mid] == nums[high]) low++;
            else if(nums[low] <= nums[mid])
            {
                if(nums[low] <= target && target <= nums[mid]) 
                  high = mid - 1;
                else
                  low = mid + 1;
            }
            else
            {
                if(nums[mid] <= target && target <= nums[high]) 
                  low = mid + 1;
                else
                  high = mid - 1;
            }
        }
        return false;
}

// 2. STANDARD OPTIMAL APPROACH: Binary Search with Symmetric Duplicate Trimming
// Time Complexity: O(log N) average, O(N/2) worst case | Space Complexity: O(1) auxiliary space
bool search_StandardOptimal(const vector<int>& nums, int target) {
    int low = 0, high = (int)nums.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (nums[mid] == target)
            return true;

        // Ambiguity condition: cannot determine which half is sorted
        if (nums[low] == nums[mid] && nums[mid] == nums[high]) {
            low++;
            high--;
            continue;
        }

        // Left half is sorted
        if (nums[low] <= nums[mid]) {
            if (nums[low] <= target && target <= nums[mid])
                high = mid - 1;
            else
                low = mid + 1;
        }
        // Right half is sorted
        else {
            if (nums[mid] <= target && target <= nums[high])
                low = mid + 1;
            else
                high = mid - 1;
        }
    }

    return false;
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

    cout << "Enter the elements of Rotated Sorted Array (with duplicates) : ";
    for (int i = 0; i < len; i++) {
        int temp_var;
        cin >> temp_var;
        vec.push_back(temp_var);
    }

    cout << "Enter target value to search : ";
    cin >> target;

    cout << "\nArray : [";
    for (int i = 0; i < len; i++) {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n\n";

    bool found_user = search_User(vec, target);
    bool found_opt = search_StandardOptimal(vec, target);

    cout << "Target present (User Approach)     : " << (found_user ? "true" : "false") << "\n";
    cout << "Target present (Standard Optimal)  : " << (found_opt ? "true" : "false") << "\n";

    return 0;
}

/* 
  =============================================================================
  SEARCH IN ROTATED SORTED ARRAY II: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. THE DUPLICATE AMBIGUITY PROBLEM:
     - In LeetCode 33 (distinct values), checking `nums[low] <= nums[mid]` decisively
       tells which half is sorted.
     - With duplicates, consider array: [3, 1, 2, 3, 3, 3, 3] or [3, 3, 3, 3, 1, 2, 3].
       Here, `nums[low] == nums[mid] == nums[high] == 3`. We cannot determine whether
       the left or right side contains the inflection point.

  2. THE RESOLUTION (TRIMMING):
     - When `nums[low] == nums[mid] && nums[mid] == nums[high]`, neither `nums[low]` nor
       `nums[high]` can be the target (because `nums[mid] != target` was already verified).
     - Safely shrink the search space from both sides: `low++; high--;` and continue.

  3. COMPLEXITY ANALYSIS:
     - Average Time Complexity : O(log N) — when duplicates are sparse.
     - Worst-case Time Complexity : O(N/2) ≈ O(N) — occurs when all or nearly all elements
       are identical (e.g., [1, 1, 1, 1, 1, 2, 1] searching for 2).
     - Space Complexity : O(1) auxiliary space.
  =============================================================================
*/