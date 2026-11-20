// Solves Median in a Row-Wise Sorted Matrix (GFG)
// 1. Brute Force (Flatten & Sort) - O(m * n * log(m * n)) Time | O(m * n) Space
// 2. Optimal (BS on Value Space + Upper Bound) - O(log(Range) * m * log n) Time | O(1) Space
#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

// ============================================================================
// 1. BRUTE FORCE: Flatten 2D Matrix into 1D Array and Sort
// Time: O(m * n * log(m * n)) | Space: O(m * n)
// ============================================================================
int median_Brute(vector<vector<int>> &mat) {
    int m = mat.size(), n = mat[0].size();
    vector<int> straight_mat;
    
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            straight_mat.push_back(mat[i][j]);
        }
    }
    
    sort(straight_mat.begin(), straight_mat.end());
    return straight_mat[straight_mat.size() / 2];
}

// ============================================================================
// 2. OPTIMAL: Binary Search on Answer Range + Row-wise Upper Bound
// Time: O(log(max_val - min_val) * m * log n) | Space: O(1)
// ============================================================================
int median_Optimal(vector<vector<int>> &mat) {
    int m = mat.size(), n = mat[0].size();
    int low = INT_MAX, high = INT_MIN;
    
    // Minimum element lies in column 0; maximum lies in column n - 1
    for (int i = 0; i < m; i++) {
        low = min(low, mat[i][0]);
        high = max(high, mat[i][n - 1]);
    }
    
    int left = (m * n) / 2;
    while (low <= high) {
        int mid = (low + high) / 2;
        int cnt = 0;
        
        // Count total elements across all rows that are <= mid
        for (int i = 0; i < m; i++) {
            auto it = upper_bound(mat[i].begin(), mat[i].end(), mid);
            cnt += it - mat[i].begin();
        }
        
        if (cnt <= left) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return low;
}

int main() {
    vector<vector<int>> mat = {
        {1, 3, 5},
        {2, 6, 9},
        {3, 6, 9}
    };

    cout << "Median (Brute Force) : " << median_Brute(mat) << "\n";
    cout << "Median (Optimal BS)  : " << median_Optimal(mat) << "\n";

    return 0;
}