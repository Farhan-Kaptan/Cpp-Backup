// Solves Find K Rotations (Rotation Count in Rotated Sorted Array) using User Binary Search O(log N) and Standard Optimal O(log N).
#include <iostream>
#include <vector>
#include <climits>

using namespace std;

// 1. USER OPTIMAL APPROACH: Binary Search Tracking Minimum Element's Index
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int findKRotation_User(vector<int> &arr) {
        int low = 0, high = arr.size() - 1;
        int index_of_mini = 0;
        while(low <= high)
        {
            if(arr[low] <= arr[high]) 
            {
                if(arr[low] < arr[index_of_mini])
                  index_of_mini = low;
                break;
            }
            
            int mid = (low + high) / 2;
            
            if(arr[low] <= arr[mid])
            {
                if(arr[low] <= arr[index_of_mini])
                  index_of_mini = low;
                low = mid + 1;
            }
            else
            {
                if(arr[mid] <= arr[index_of_mini])
                  index_of_mini = mid;
                high = mid - 1;
            }
        }
        return index_of_mini;
}

// 2. STANDARD OPTIMAL ALTERNATIVE: Overflow-Safe Binary Search with Direct Value Tracking
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int findKRotation_StandardOptimal(const vector<int> &arr) {
    int low = 0, high = (int)arr.size() - 1;
    int ans_index = 0;
    int mini_val = INT_MAX;

    while (low <= high) {
        // If search space is already sorted, arr[low] is the smallest element
        if (arr[low] <= arr[high]) {
            if (arr[low] < mini_val) {
                ans_index = low;
            }
            break;
        }

        int mid = low + (high - low) / 2;

        // Left half is sorted: smallest in left half is arr[low]
        if (arr[low] <= arr[mid]) {
            if (arr[low] < mini_val) {
                mini_val = arr[low];
                ans_index = low;
            }
            low = mid + 1; // Search the unsorted right half
        }
        // Right half is sorted: smallest in right half is arr[mid]
        else {
            if (arr[mid] < mini_val) {
                mini_val = arr[mid];
                ans_index = mid;
            }
            high = mid - 1; // Search the unsorted left half
        }
    }

    return ans_index;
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

    int k_user = findKRotation_User(vec);
    int k_opt  = findKRotation_StandardOptimal(vec);

    cout << "Number of Rotations (User Approach)     : " << k_user << "\n";
    cout << "Number of Rotations (Standard Optimal)  : " << k_opt  << "\n";

    return 0;
}

/* 
  =============================================================================
  FIND K ROTATION: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM DEFINITION:
     - An array sorted in ascending order was rotated right (clockwise) by K positions.
     - Find the value of K.
     - Example: [4, 5, 1, 2, 3] -> original array was [1, 2, 3, 4, 5], rotated right 2 times -> K = 2.

  2. CORE EQUIVALENCE:
     - The number of right rotations K equals the index of the minimum element in the array.
     - Finding K is functionally identical to LeetCode 153 (Find Minimum in Rotated Sorted Array),
       except instead of returning the minimum value itself, return its index.

  3. COMPLEXITY:
     - Time Complexity: O(log N) — Eliminates half the search range in each iteration.
     - Space Complexity: O(1) auxiliary space.
  =============================================================================
*/