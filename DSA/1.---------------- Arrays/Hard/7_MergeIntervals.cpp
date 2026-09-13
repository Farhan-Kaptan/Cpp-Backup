// Solves Merge Overlapping Subintervals using Brute Force O(N^2), User State-Tracker O(N log N), and Standard Optimal In-Place Extension O(N log N).
#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

// 1. ABSOLUTE BRUTE FORCE APPROACH: Nested Scan to Group Overlapping Intervals
// Time Complexity: O(N log N) + O(N^2) | Space Complexity: O(1) auxiliary space (excluding result)
vector<vector<int>> MergeIntervals_BruteForce(vector<vector<int>>& intervals)
{
    int n = intervals.size();
    if (n <= 1)
        return intervals;

    sort(intervals.begin(), intervals.end());
    vector<vector<int>> ans;

    for (int i = 0; i < n; i++)
    {
        int start = intervals[i][0];
        int end = intervals[i][1];

        // Skip intervals already merged into previous groups
        if (!ans.empty() && end <= ans.back()[1])
            continue;

        for (int j = i + 1; j < n; j++)
        {
            if (intervals[j][0] <= end)
            {
                end = max(end, intervals[j][1]);
            }
            else
            {
                break;
            }
        }
        ans.push_back({start, end});
    }
    return ans;
}

// 2. USER APPROACH (Variety 1): Pointer & Boundary State Tracker
// Time Complexity: O(N log N) | Space Complexity: O(1) auxiliary space (excluding result)
vector<vector<int>> MergeIntervals_User_StateTracker(vector<vector<int>>& intervals)
{
    vector<vector<int>> ans;
    sort(intervals.begin(), intervals.end());
    int pre_num = INT_MIN;
    int j = -1;

    for (auto it : intervals)
    {
        if (pre_num >= it[0])
        {
            if (pre_num < it[1])
                ans[j][1] = it[1];
        }
        else
        {
            ans.push_back({it[0], it[1]});
            j++;
        }
        if (pre_num < it[1])
            pre_num = it[1];
    }
    return ans;
}

// 3. STANDARD OPTIMAL APPROACH (Variety 2): Dynamic Single-Pass using ans.back()
// Time Complexity: O(N log N) | Space Complexity: O(1) auxiliary space (excluding result)
vector<vector<int>> MergeIntervals_Optimal_BackCheck(vector<vector<int>>& intervals)
{
    vector<vector<int>> ans;
    sort(intervals.begin(), intervals.end());

    for (int i = 0; i < intervals.size(); i++)
    {
        if (ans.empty() || ans.back()[1] < intervals[i][0])
        {
            ans.push_back(intervals[i]);
        }
        else
        {
            ans.back()[1] = max(ans.back()[1], intervals[i][1]);
        }
    }
    return ans;
}

int main()
{
    int n;
    cout << "Enter number of intervals : ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid number of intervals.\n";
        return 0;
    }

    vector<vector<int>> intervals(n, vector<int>(2));
    cout << "Enter each interval as (start end):\n";
    for (int i = 0; i < n; i++)
    {
        cin >> intervals[i][0] >> intervals[i][1];
    }

    cout << "\nInput Intervals : [";
    for (int i = 0; i < n; i++)
    {
        cout << "[" << intervals[i][0] << ", " << intervals[i][1] << "]";
        if (i != n - 1)
            cout << ", ";
    }
    cout << "]\n\n";

    vector<vector<int>> merged = MergeIntervals_Optimal_BackCheck(intervals);

    cout << "Merged Intervals : [";
    for (size_t i = 0; i < merged.size(); i++)
    {
        cout << "[" << merged[i][0] << ", " << merged[i][1] << "]";
        if (i != merged.size() - 1)
            cout << ", ";
    }
    cout << "]\n";

    return 0;
}

/* 
  =============================================================================
  MERGE OVERLAPPING SUBINTERVALS: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM SUMMARY:
     - Given an array of intervals where intervals[i] = [start_i, end_i], merge all
       overlapping intervals and return an array of the non-overlapping intervals.

  2. KEY INTUITION (SORTING):
     - By sorting intervals by their start points `intervals[i][0]`, any overlapping
       intervals are guaranteed to appear contiguously next to each other.

  3. APPROACH COMPARISONS:
     - Brute Force        : O(N log N) + O(N^2) time, O(1) space. Sorts array, selects interval i,
                            and checks subsequent intervals to expand `end` until a disjoint one is found.
     - User State Tracker : O(N log N) time, O(1) space. Tracks previous maximum end (`pre_num`)
                            and updates `ans[j][1]` directly using manual index pointer `j`.
     - Optimal Back Check : O(N log N) time, O(1) space. Eliminates extra tracker variables by
                            directly checking `ans.back()[1] < intervals[i][0]` and updating `max()` in-place.

  4. OVERLAP CONDITION:
     - Two sorted intervals A and B overlap if: `A[end] >= B[start]`.
     - Merged interval becomes: `[A[start], max(A[end], B[end])]`.
  =============================================================================
*/