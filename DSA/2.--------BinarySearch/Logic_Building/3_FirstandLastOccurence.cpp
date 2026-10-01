// Solves Find First and Last Position of Element in Sorted Array (LeetCode 34) using Bound Reductions O(log N) and Direct Binary Search Passes O(log N).
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 1. USER APPROACH (Variety 1): Lower Bound + Upper Bound Composition
// Time Complexity: 2 * O(log N) = O(log N) | Space Complexity: O(1) auxiliary space
class Solution_BoundComposition {
public:
    int lowerBound(vector<int> & nums, int target)
    {
        int low = 0, high = nums.size() - 1;
        int lower_bound = -1;
        while(low <= high)
        {
            int mid = high - (high - low) / 2;
            if(nums[mid] >= target)
            {
                lower_bound = mid;
                high = mid - 1;
            }
            else 
             low = mid + 1;
        }
        return lower_bound;
    }

    int upperBound(vector<int> & nums, int target)
    {
        int low = 0, high = nums.size() - 1;
        int upper_bound = -1;
        while(low <= high)
        {
            int mid = high - (high - low) / 2;
            if(nums[mid] > target)
            {
                upper_bound = mid;
                high = mid - 1;
            }
            else
             low = mid + 1;
        }
        return upper_bound;
    }

    vector<int> searchRange(vector<int>& nums, int target) {
        int lowerb = lowerBound(nums, target);
        int upperb = upperBound(nums, target);

        if(lowerb == -1 || nums[lowerb] != target) return {-1, -1};

        if(upperb != -1) upperb = upperb - 1;
        else upperb = nums.size() - 1;

        return {lowerb, upperb};
    }
};

// 2. USER APPROACH (Variety 2): Direct Dual Binary Search Passes
// Time Complexity: 2 * O(log N) = O(log N) | Space Complexity: O(1) auxiliary space
vector<int> searchRange_DirectTwoPass(vector<int>& nums, int target) {
    int low = 0, high = nums.size() - 1;
    int first = -1, last = -1 ;
    while(low <= high)
    {
        int mid = (low + high) / 2;
        if (nums[mid] >= target)
        {
            if(nums[mid] == target) first = mid;
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }
    if (first == -1) return {-1, -1};

    low = first, high = nums.size() - 1;
    while(low <= high)
    {
        int mid = (low + high) / 2;
        if(nums[mid] > target)
        {
            high = mid - 1;
        }
        else               // Number at index first of array ans after it is always >=  target 
        {                  // Since it's a sorted array
            last = mid;
            low = mid + 1;
        }
    }
    return {first, last};
}

// 3. STANDARD STL APPROACH: Built-in lower_bound and upper_bound
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
vector<int> searchRange_STL(const vector<int>& nums, int target) {
    auto lb = lower_bound(nums.begin(), nums.end(), target);
    if (lb == nums.end() || *lb != target) {
        return {-1, -1};
    }
    auto ub = upper_bound(nums.begin(), nums.end(), target);
    return {(int)(lb - nums.begin()), (int)(ub - nums.begin() - 1)};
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

    Solution_BoundComposition sol1;
    vector<int> res1 = sol1.searchRange(vec, target);
    vector<int> res2 = searchRange_DirectTwoPass(vec, target);
    vector<int> res3 = searchRange_STL(vec, target);

    cout << "Range (Bound Composition)  : [" << res1[0] << ", " << res1[1] << "]\n";
    cout << "Range (Direct Two Pass)    : [" << res2[0] << ", " << res2[1] << "]\n";
    cout << "Range (STL Approach)       : [" << res3[0] << ", " << res3[1] << "]\n";

    return 0;
}

/* 
  =============================================================================
  FIRST AND LAST OCCURRENCE: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM SUMMARY:
     - Given an array of integers nums sorted in non-decreasing order, find the starting
       and ending position of a given target value[cite: 12].
     - If target is not found in the array, return [-1, -1][cite: 12].
     - Required runtime complexity: O(log N).

  2. APPROACH COMPARISONS:
     - Bound Composition:
         - First occurrence = lower_bound(target) (smallest index where nums[i] >= target)[cite: 12].
         - If lower_bound doesn't equal target or is out of bounds, target is absent[cite: 12].
         - Last occurrence = upper_bound(target) - 1 (smallest index where nums[i] > target, minus 1)[cite: 12].
     - Direct Binary Search:
         - Pass 1: When nums[mid] == target, save candidate index and push high = mid - 1 to find earlier instances[cite: 12].
         - Pass 2: Search from `low = first` up to `n - 1`, saving candidate index and pushing low = mid + 1 to find later instances[cite: 12].

  3. COUNTING TOTAL OCCURRENCES:
     - If asked to count occurrences of target in a sorted array:
         count = (last - first + 1) if first != -1 else 0.

  4. COMPLEXITY:
     - Time Complexity: O(log N) — Two binary search passes.
     - Space Complexity: O(1) auxiliary space.
  =============================================================================
*/