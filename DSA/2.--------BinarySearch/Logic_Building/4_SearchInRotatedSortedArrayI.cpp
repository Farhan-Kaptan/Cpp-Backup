// Solves Search in Rotated Sorted Array (LeetCode 33 - Distinct Elements) using Binary Search on Sorted Halves O(log N).
#include <iostream>
#include <vector>

using namespace std;

// 1. USER OPTIMAL APPROACH: Binary Search via Sorted Half Identification
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int search_User(vector<int>& nums, int target) {
        int low = 0, high = nums.size() - 1;
        while(low <= high)
        {
            int mid = (low + high) / 2;
            if (nums[mid] == target) return mid;
            
            if (nums[low] <= nums[mid])    // Left Half Sorted
            {
                if(nums[low] <= target && target <= nums[mid]) 
                  high = mid - 1;
                else 
                  low = mid + 1;
            }
            else                           // Right Half Sorted
            {
                if(nums[mid] <= target && target <= nums[high])
                  low = mid + 1;
                else
                  high = mid - 1;
            }
        }
        return -1;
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

    cout << "Enter the elements of Rotated Sorted Array : ";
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

    int index_user = search_User(vec, target);

    cout << "Target index (User Approach)     : " << index_user << "\n";

    return 0;
}

/* 
  =============================================================================
  SEARCH IN ROTATED SORTED ARRAY: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. CORE INSIGHT:
     - In any rotated sorted array, splitting the array at `mid` always divides it
       such that at least one of the two halves (left or right) is completely sorted.

  2. ALGORITHM LOGIC:
     - Step 1: Identify which half is sorted:
         - If `nums[low] <= nums[mid]`, the left half is sorted.
         - Else, the right half is sorted.
     - Step 2: Check if target lies within the range of the sorted half:
         - If left is sorted and `nums[low] <= target <= nums[mid]`:
             Target is in left half -> search left (`high = mid - 1`).
           Else:
             Search right (`low = mid + 1`).
         - If right is sorted and `nums[mid] <= target <= nums[high]`:
             Target is in right half -> search right (`low = mid + 1`).
           Else:
             Search left (`high = mid - 1`).

  3. DUPLICATE ELEMENTS CAVEAT (LeetCode 81):
     - If elements are not distinct, `nums[low] == nums[mid] == nums[high]` can occur,
       making it impossible to determine which half is sorted.
     - Fix for duplicates: Trim the search boundary (`low++; high--; continue;`).
     - Worst-case time with duplicates degrades to O(N).

  4. COMPLEXITY (UNIQUE ELEMENTS):
     - Time Complexity: O(log N) — Search range halves in every step.
     - Space Complexity: O(1) auxiliary space.
  =============================================================================
*/