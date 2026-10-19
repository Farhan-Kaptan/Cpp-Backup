// Solves Find Peak Element (LeetCode 162) using:
// 1. User Approach 1: Flag-based with in-loop boundary conditions[cite: 7]
// 2. User Approach 2: Flag-based with chained condition check[cite: 7]
// 3. User Approach 3: Streamlined in-loop boundary checks with direct return (no flag)
// 4. Striver's Standard Optimal Approach: Edge pre-checks with clean [1, n-2] search space
#include <iostream>
#include <vector>

using namespace std;

// 1. USER APPROACH 1: Full Range [0, n - 1] with In-Loop Boundary Guards and Flag[cite: 7]
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int findPeakElement_User1(vector<int>& nums) {
    int n = nums.size();
    int low = 0, high = n - 1;
    while(low <= high)
    {
        int mid = (low + high) / 2;
        bool flag = true;
        if(mid != 0 && nums[mid - 1] > nums[mid])
        {
            flag = false; 
            high = mid - 1;
        }
        else if(mid != n - 1 && nums[mid] < nums[mid + 1])
        {
            flag = false;
            low = mid + 1;
        }
        if(flag) return mid;
    }
    return -1;
}

// 2. USER APPROACH 2: Full Range [0, n - 1] with Chained Flag Verification[cite: 7]
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int findPeakElement_User2(vector<int>& nums) {
    int n = nums.size();
    int low = 0, high = n - 1;
    while(low <= high)
    {
        int mid = (low + high) / 2;
        bool flag = true;
        if(mid != 0 && nums[mid - 1] > nums[mid])
        {
            flag = false; 
            high = mid - 1;
        }
        if(flag == true && mid != n - 1 && nums[mid] < nums[mid + 1])
        {
            flag = false;
            low = mid + 1;
        }
        if(flag) return mid;
    }
    return -1;
}

// 3. USER APPROACH 3: Streamlined Direct In-Loop Boundary Branching (No Flag)
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int findPeakElement_User3(vector<int>& nums) {
    int n = nums.size();
    int low = 0, high = n - 1;
    while(low <= high)
    {
        int mid = (low + high) / 2;
        if(mid != 0 && nums[mid - 1] > nums[mid])
            high = mid - 1;
        else if(mid != n - 1 && nums[mid] < nums[mid + 1])
            low = mid + 1;
        else 
            return mid;
    }
    return -1;
}

// 4. STRIVER'S STANDARD OPTIMAL APPROACH: Pre-Check Edges & Safe Core Search [1, n - 2]
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int findPeakElement_Striver(vector<int>& arr) {
    int n = arr.size();
    
    // Edge case 1: Single element array is trivially a peak
    if (n == 1) return 0;
    
    // Edge case 2: First element is greater than its right neighbor
    if (arr[0] > arr[1]) return 0;
    
    // Edge case 3: Last element is greater than its left neighbor
    if (arr[n - 1] > arr[n - 2]) return n - 1;

    // Search strictly within internal indices; guarantees arr[mid - 1] and arr[mid + 1] exist
    int low = 1, high = n - 2;
    while (low <= high) {
        int mid = (low + high) / 2;

        // Condition for peak element
        if (arr[mid] > arr[mid - 1] && arr[mid] > arr[mid + 1]) {
            return mid; //
        }
        // If we are on an increasing slope, a peak must lie to the right
        else if (arr[mid] > arr[mid - 1]) {
            low = mid + 1; //
        }
        // If we are on a decreasing slope or in a valley, a peak must lie to the left
        else {
            high = mid - 1; //
        }
    }

    return -1; //
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid array size.\n";
        return 0;
    }

    vector<int> nums(n);
    cout << "Enter array elements: ";
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    cout << "\nnums: [";
    for (int i = 0; i < n; i++) {
        cout << nums[i] << (i == n - 1 ? "" : ", ");
    }
    cout << "]\n\n";

    int peak1 = findPeakElement_User1(nums);
    int peak2 = findPeakElement_User2(nums);
    int peak3 = findPeakElement_User3(nums);
    int peak4 = findPeakElement_Striver(nums);

    cout << "Peak Index (User 1 - Flag)         : " << peak1 << " (Value: " << nums[peak1] << ")\n";
    cout << "Peak Index (User 2 - Chained Flag) : " << peak2 << " (Value: " << nums[peak2] << ")\n";
    cout << "Peak Index (User 3 - Direct Return): " << peak3 << " (Value: " << nums[peak3] << ")\n";
    cout << "Peak Index (Striver Standard)      : " << peak4 << " (Value: " << nums[peak4] << ")\n";

    return 0;
}

/* 
  =============================================================================
  FIND PEAK ELEMENT: REVISION NOTES & CODE MECHANICS
  =============================================================================

  1. PROBLEM DEFINITION:
     - An element is a peak if it is strictly greater than its neighbors.
     - For boundaries: nums[-1] = nums[n] = -∞.
     - Return the index of any peak in O(log N) time.

  2. EVOLUTION OF YOUR CODE:
     - Approach 1 & 2: Maintained an explicit `bool flag` inside the loop to track
       whether the element was invalidated as a peak before deciding whether to return or branch[cite: 7].
     - Approach 3: Dropped the flag entirely. If it slopes downward to the left, move left;
       if it slopes upward to the right, move right; otherwise, neither slope condition
       holds, meaning `mid` must be greater than or equal to both neighbors -> immediate return.

  3. WHY STRIVER'S [1, n - 2] BOUNDARY SPLIT IS PREFERRED IN INTERVIEWS:
     - By handling index 0 and index n - 1 outside the loop, `low` and `high` start at
       `1` and `n - 2`.
     - This guarantees `mid - 1` and `mid + 1` are always valid indices, eliminating
       every `mid != 0` and `mid != n - 1` boundary check inside the while loop.

  4. COMPLEXITY:
     - Time Complexity: O(log N) across all versions.
     - Space Complexity: O(1) auxiliary space across all versions.
  =============================================================================
*/