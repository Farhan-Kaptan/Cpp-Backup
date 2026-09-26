// Solves Floor and Ceil in a Sorted Array using User Unified Binary Search O(log N) and Decoupled Lower Bound Logic O(log N).
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 1. USER OPTIMAL APPROACH: Unified Single-Pass Binary Search for Floor and Ceil
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
pair<int, int> findFloorCeil_User(const vector<int>& arr, int k) {
    int floor = -1, ceiling = -1;
    int low = 0, high = arr.size() - 1;
    while(low <= high)
    {
     int mid = (low + high) / 2;
     if(arr[mid] == k) 
       return {k, k};
     else if (arr[mid] < k)
     {
        floor = arr[mid];
        low = mid + 1;
     }
     else
     {
        ceiling = arr[mid];
        high = mid - 1;
     }
    }
    return {floor, ceiling};
}

// 2. STANDARD OPTIMAL ALTERNATIVE: Overflow-Safe Unified Binary Search
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
pair<int, int> findFloorCeil_StandardOptimal(const vector<int>& arr, int k) {
    int floor_val = -1, ceil_val = -1;
    int low = 0, high = (int)arr.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == k) {
            return {k, k};
        } else if (arr[mid] < k) {
            floor_val = arr[mid]; // candidate for floor (largest element <= k)
            low = mid + 1;        // look for a closer candidate in right half
        } else {
            ceil_val = arr[mid];  // candidate for ceil (smallest element >= k)
            high = mid - 1;       // look for a closer candidate in left half
        }
    }

    return {floor_val, ceil_val};
}

// 3. STANDARD DECOUPLED APPROACH: Separate Floor and Ceil Functions (Lower Bound Mapping)
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int findFloor(const vector<int>& arr, int k) {
    int low = 0, high = (int)arr.size() - 1;
    int ans = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] <= k) {
            ans = arr[mid];
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return ans;
}

int findCeil(const vector<int>& arr, int k) {
    int low = 0, high = (int)arr.size() - 1;
    int ans = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] >= k) {
            ans = arr[mid];
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return ans;
}

pair<int, int> findFloorCeil_Decoupled(const vector<int>& arr, int k) {
    return {findFloor(arr, k), findCeil(arr, k)};
}

int main() {
    vector<int> vec;
    int len, k;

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

    cout << "Enter target value (k) : ";
    cin >> k;

    cout << "\nArray : [";
    for (int i = 0; i < len; i++) {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n\n";

    pair<int, int> res_user = findFloorCeil_User(vec, k);
    pair<int, int> res_opt = findFloorCeil_StandardOptimal(vec, k);

    cout << "User Approach       -> Floor: " << res_user.first << ", Ceil: " << res_user.second << "\n";
    cout << "Standard Optimal    -> Floor: " << res_opt.first  << ", Ceil: " << res_opt.second  << "\n";

    return 0;
}

/* 
  =============================================================================
  FLOOR AND CEIL IN SORTED ARRAY: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. DEFINITIONS:
     - Floor of k   : The largest element in the array that is smaller than or equal to k (arr[i] <= k).
     - Ceiling of k : The smallest element in the array that is greater than or equal to k (arr[i] >= k).
     - Return -1 for floor if no element is <= k.
     - Return -1 for ceiling if no element is >= k.

  2. UNIFIED BINARY SEARCH INTUITION:
     - If arr[mid] == k: Both floor and ceiling are k. Return immediately.
     - If arr[mid] < k : arr[mid] can be the floor. Record `floor = arr[mid]` and shift `low = mid + 1` to search for larger candidates.
     - If arr[mid] > k : arr[mid] can be the ceiling. Record `ceiling = arr[mid]` and shift `high = mid - 1` to search for smaller candidates.

  3. RELATION TO STL:
     - Ceiling is directly equivalent to the value at `std::lower_bound(arr.begin(), arr.end(), k)`.
     - Floor is equivalent to the element immediately before `std::upper_bound(arr.begin(), arr.end(), k)`.

  4. COMPLEXITY:
     - Time Complexity: O(log N) — Unified single binary search pass.
     - Space Complexity: O(1) auxiliary space.
  =============================================================================
*/