// Solves Kth Missing Positive Number (LeetCode 1539) using Brute Simulation O(N + MaxVal),
// Linear Shifting O(N), and Optimal Binary Search O(log N).
#include <iostream>
#include <vector>

using namespace std;

// 1. USER BRUTE FORCE: Explicit Missing Number Buffer Generation
// Time Complexity: O(N + arr.back()) | Space Complexity: O(max(missing_numbers)) auxiliary space
int findKthPositive_BruteForce(vector<int>& arr, int k) {
    vector<int> miss_num;
    
    for(int i = 0; i < arr.size(); i++)
    {
        int low;
        if(i != 0) low = arr[i - 1]; 
        else low = 0;
        int high = arr[i];
        for(int j = low + 1; j <= high - 1; j++) 
        {
            miss_num.push_back(j);
        }
    }

    int len = miss_num.size();
    if(k <= len)
      return miss_num[k - 1];
    return k - len + arr[arr.size() - 1];
}

// 2. USER LINEAR SHIFT: O(N) In-Place Constant Space
// Time Complexity: O(N) | Space Complexity: O(1) auxiliary space
int findKthPositive_Linear(vector<int>& arr, int k) {
    for(int i = 0; i < arr.size(); i++)
    {
        if(arr[i] <= k) k++;
        else break;
    }
    return k;
}

// 3. USER OPTIMAL: Binary Search on Missing Count
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int findKthPositive_BinarySearch(vector<int>& arr, int k) {
    int low = 0, high = arr.size() - 1;
    while(low <= high)
    {
        int mid = low + (high - low) / 2;
        int missing = arr[mid] - (mid + 1);
        if(missing < k) low = mid + 1;
        else high = mid - 1;
    }
    return k + low;
}

int main() {
    int n, k;
    cout << "Enter size of sorted positive array: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid array size.\n";
        return 0;
    }

    vector<int> arr(n);
    cout << "Enter strictly increasing positive elements: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cout << "Enter k: ";
    cin >> k;

    cout << "\narr: [";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << (i == n - 1 ? "" : ", ");
    }
    cout << "], k = " << k << "\n\n";

    int ans_brute  = findKthPositive_BruteForce(arr, k);
    int ans_linear = findKthPositive_Linear(arr, k);
    int ans_bs     = findKthPositive_BinarySearch(arr, k);

    cout << "Kth Missing (Brute Force Buffer) : " << ans_brute  << "\n";
    cout << "Kth Missing (Linear Shift)       : " << ans_linear << "\n";
    cout << "Kth Missing (Optimal BS)         : " << ans_bs     << "\n";

    return 0;
}

/* 
  =============================================================================
  KTH MISSING POSITIVE NUMBER: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM DEFINITION:
     - Given an array `arr` of positive integers sorted in strictly increasing order,
       and an integer `k`, return the `k`-th positive integer missing from `arr`.

  2. MISSING FORMULA AT ANY INDEX:
     - In an ideal array with zero missing numbers, index `i` contains value `i + 1`.
     - Therefore, at any index `i`, total numbers missing up to that index:
         missing(i) = arr[i] - (i + 1)
     - Because `arr` is strictly increasing, `missing(i)` is monotonically non-decreasing.

  3. BINARY SEARCH TERMINATION MATH:
     - When `low <= high` loop finishes, `high` ends at the largest index where
       `missing(high) < k`, and `low = high + 1`.
     - Number of missing integers still needed beyond `arr[high]`:
         remaining = k - missing(high)
                   = k - (arr[high] - (high + 1))
     - The answer is:
         ans = arr[high] + remaining
             = arr[high] + k - arr[high] + high + 1
             = high + 1 + k
             = low + k

  4. COMPLEXITY:
     - Brute Force: Time: O(N + arr.back()), Space: O(max(missing_numbers)).
     - Linear Scan: Time: O(N), Space: O(1) auxiliary space.
     - Binary Search: Time: O(log N), Space: O(1) auxiliary space.
  =============================================================================
*/