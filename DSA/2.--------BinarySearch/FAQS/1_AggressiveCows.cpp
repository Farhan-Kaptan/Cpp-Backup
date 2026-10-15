// Solves Aggressive Cows (SPOJ / GFG / LC 1552) using Linear Search O(N * (max-min))
// and Optimal Binary Search on Answer Space [1, max(stalls) - min(stalls)].
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Greedy Feasibility Check: Can we place `cows` with at least `min_dis` between every pair?
// Time: O(N) | Space: O(1)
bool Distance_possible(const vector<int> &arr, int min_dis, int cows)
{
    int cnt = 1, pre_stall = 0;
    for(int i = 1; i < arr.size(); i++)
    {
        if(arr[i] - arr[pre_stall] >= min_dis)
        {
            cnt++;
            pre_stall = i;
        }
        if(cnt == cows) return true;
    }
    return false;
}

// 1. USER APPROACH: Linear Scan on Answer Space
// Time Complexity: O(N log N + N * (max - min)) | Space Complexity: O(1) auxiliary space
int aggressiveCows_Linear(vector<int> &arr, int k) {
    sort(arr.begin(), arr.end());
    int i;
    for(i = 1; i <= arr.back() - arr[0] + 1; i++)
    {
        if(!Distance_possible(arr, i, k)) return i - 1;
    }
    return 0;
}

// 2. USER OPTIMAL: Binary Search on Answer Space
// Time Complexity: O(N log N + N * log(max - min)) | Space Complexity: O(1) auxiliary space
int aggressiveCows_BinarySearch(vector<int> &arr, int k) {
    sort(arr.begin(), arr.end());
    int low = 1, high = arr.back() - arr[0];
    while(low <= high)
    {
        int mid = low + (high - low) / 2;
        if(Distance_possible(arr, mid, k)) 
            low = mid + 1;  // Try finding a larger minimum distance
        else 
            high = mid - 1; // Distance too large to place k cows
    }
    return high; // high ends at the largest valid distance
}

int main() {
    int n, k;
    cout << "Enter number of stalls: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid number of stalls.\n";
        return 0;
    }

    vector<int> stalls(n);
    cout << "Enter stall coordinates: ";
    for (int i = 0; i < n; i++) {
        cin >> stalls[i];
    }

    cout << "Enter number of cows k: ";
    cin >> k;

    cout << "\nStalls: [";
    for (int i = 0; i < n; i++) {
        cout << stalls[i] << (i == n - 1 ? "" : ", ");
    }
    cout << "], k = " << k << "\n\n";

    vector<int> stalls_copy = stalls;
    int ans_linear = aggressiveCows_Linear(stalls, k);
    int ans_bs     = aggressiveCows_BinarySearch(stalls_copy, k);

    cout << "Max Min-Distance (Linear Scan) : " << ans_linear << "\n";
    cout << "Max Min-Distance (Optimal BS)  : " << ans_bs     << "\n";

    return 0;
}

/* 
  =============================================================================
  AGGRESSIVE COWS: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM DEFINITION:
     - Given stall coordinates and `k` cows, assign each cow to a stall such that
       the minimum distance between any two cows is maximized.

  2. SEARCH SPACE & MONOTONICITY:
     - Low: `1` (minimum conceivable stall separation).
     - High: `arr.back() - arr[0]` (maximum distance between the two ends after sorting).
     - Monotonicity:
         - If distance `D` is possible, all smaller distances `< D` are also possible.
         - If distance `D` is impossible, all larger distances `> D` are also impossible.
     - Therefore, search space is ordered: [T, T, T, ..., T, F, F, F].
     - Our goal is to find the **last True** (`high` when loop terminates).

  3. SORTING REQUIREMENT:
     - The coordinates must be sorted first to allow sequential greedy placement
       in O(N) time. Sorting takes O(N log N).

  4. COMPLEXITY:
     - Linear Scan: O(N log N + N * (max - min))
     - Binary Search: O(N log N + N * log(max - min))
     - Space: O(1) auxiliary space (ignoring sorting recursion stack).
  =============================================================================
*/