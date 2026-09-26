// Solves Lower Bound (First index where nums[mid] >= x) using User Binary Search O(log N) and STL lower_bound O(log N).
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 1. USER OPTIMAL APPROACH: Iterative Binary Search for Lower Bound
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int lowerBound_User(vector<int>& nums, int x) {
    int low = 0, high = nums.size() - 1;
    int index = nums.size();
    while(low <= high)
    {
        int mid = (low + high) / 2;
        if(nums[mid] >= x)
        {
            index = mid;
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    return index;
}

// 2. STANDARD OPTIMAL ALTERNATIVE: Binary Search with Overflow-Safe Mid
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int lowerBound_StandardOptimal(const vector<int>& nums, int x) {
    int low = 0, high = (int)nums.size() - 1;
    int index = nums.size();

    while (low <= high) {
        // Prevents signed integer overflow when (low + high) exceeds INT_MAX
        int mid = low + (high - low) / 2;

        if (nums[mid] >= x) {
            index = mid;
            high = mid - 1; // Look for smaller valid index in left half
        } else {
            low = mid + 1;  // Look in right half
        }
    }
    return index;
}

// 3. STANDARD STL APPROACH: Built-in std::lower_bound
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int lowerBound_STL(const vector<int>& nums, int x) {
    auto it = lower_bound(nums.begin(), nums.end(), x);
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

    int ans_user = lowerBound_User(vec, x);
    int ans_stl = lowerBound_STL(vec, x);

    cout << "Lower Bound index (User Approach) : " << ans_user << "\n";
    cout << "Lower Bound index (STL Approach)  : " << ans_stl << "\n";

    return 0;
}

/* 
  =============================================================================
  LOWER BOUND: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. DEFINITION:
     - The Lower Bound of `x` is the smallest index `i` such that `nums[i] >= x`.
     - If all elements in the array are strictly smaller than `x`, the lower bound
       is equal to `nums.size()` (n).

  2. SEARCH SPACE REDUCTION:
     - If `nums[mid] >= x`: `mid` is a potential answer. Record `index = mid` and
       search the left half (`high = mid - 1`) to find a smaller valid index.
     - If `nums[mid] < x`: `mid` cannot be the answer, and neither can any index
       to its left. Discard the left half (`low = mid + 1`).

  3. COMPLEXITY:
     - Time Complexity: O(log N) — Search interval halves each iteration.
     - Space Complexity: O(1) auxiliary space.

  4. C++ STL EQUIVALENT:
     - `lower_bound(nums.begin(), nums.end(), x) - nums.begin()`
  =============================================================================
*/