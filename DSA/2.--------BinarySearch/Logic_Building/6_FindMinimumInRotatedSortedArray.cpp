// Solves Find Minimum in Rotated Sorted Array (LeetCode 153 - Unique Elements) using Binary Search O(log N).
#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

// 1. USER ATTEMPT: 3-Point Boundary Min Tracking with Half Redirection
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int findMin_User_ThreePointTrack(vector<int>& nums) {
        int low = 0, high = nums.size() - 1;
        int mini = INT_MAX;
        while (low <= high)
        {
            int mid = (low + high) / 2;
            mini = min(min(mini, nums[low]), min(nums[mid], nums[high]));
            if(nums[low] <= nums[mid])
            {
                if(nums[low] <= mini && mini <= nums[mid])
                  high = mid - 1;
                else
                  low = mid + 1;
            }
            else
              high = mid - 1;
        }
        return mini;
}

// 2. USER OPTIMAL APPROACH: Binary Search with Sorted Subarray Early Exit
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int findMin_Optimal_EarlyExitCheck(vector<int>& nums) {
        int low = 0, high = nums.size() - 1;
        int mini = INT_MAX;
        while(low <= high)
        {
            int mid = (low + high) / 2;
            if(nums[low] <= nums[mid] && nums[mid] <= nums[high])
            {
                mini = min(mini,nums[low]);
                break;
            }

            if(nums[low] <= nums[mid])
            {
                mini = min(nums[low], mini);
                low = mid + 1;
            }
            else
            {
                mini = min(nums[mid], mini);
                high = mid - 1;
            }
        }
        return mini;
}

int main() {
    vector<int> vec;
    int len;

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

    cout << "\nArray : [";
    for (int i = 0; i < len; i++) {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n\n";

    int min_user1 = findMin_User_ThreePointTrack(vec);
    int min_user2 = findMin_Optimal_EarlyExitCheck(vec);

    cout << "Minimum (User Three-Point Track) : " << min_user1 << "\n";
    cout << "Minimum (Optimal Early Exit)     : " << min_user2 << "\n";

    return 0;
}

/* 
  =============================================================================
  FIND MINIMUM IN ROTATED SORTED ARRAY: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. CORE INTUITION:
     - In a rotated sorted array with distinct elements, at least one half is always sorted.
     - In any sorted segment [low...high], the minimum element is always `nums[low]`.
     - We record `nums[low]` as a candidate minimum and eliminate that half, continuing
       the search in the unsorted half where the inflection/rotation point lies.

  2. EARLY TERMINATION OPTIMIZATION:
     - When `nums[low] <= nums[mid] && nums[mid] <= nums[high]`, the entire remaining subsegment is already sorted.
     - `nums[low]` is guaranteed to be smaller than all elements from `low` to `high`.
     - We can update `mini = min(mini, nums[low])` and `break` immediately, skipping further iterations.

  3. COMPLEXITY:
     - Time Complexity: O(log N) — Halves the search space at each iteration.
     - Space Complexity: O(1) auxiliary space.
  =============================================================================
*/