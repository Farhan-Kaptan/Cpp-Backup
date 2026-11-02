// Solves Find a Peak Element II (LeetCode 1901)
// 1. Brute Force (Global Maximum)                 - O(m * n) Time | O(1) Space
// 2. Better (Check All 4 Neighbors for Every Cell)- O(m * n) Time | O(1) Space
// 3. Optimal 1 (Binary Search on Rows)            - O(n * log m) Time | O(1) Space
// 4. Optimal 2 (Binary Search on Columns)         - O(m * log n) Time | O(1) Space
#include <iostream>
#include <vector>

using namespace std;

// ============================================================================
// 1. BRUTE FORCE: Global Maximum of the Matrix
// Any global maximum is strictly greater than or equal to all matrix elements,
// hence it is guaranteed to be strictly greater than its neighbors.
// Time: O(m * n) | Space: O(1)
// ============================================================================
vector<int> findPeakGrid_Brute(const vector<vector<int>>& mat) {
    int m = mat.size(), n = mat[0].size();
    int max_val = -1;
    vector<int> peak = {-1, -1};

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (mat[i][j] > max_val) {
                max_val = mat[i][j];
                peak = {i, j};
            }
        }
    }
    return peak;
}

// ============================================================================
// 2. BETTER: Check 4 Neighbors of Every Cell Sequentially
// Directly tests the peak definition on every cell until one satisfies all sides.
// Time: O(m * n) | Space: O(1)
// ============================================================================
vector<int> findPeakGrid_Better(const vector<vector<int>>& mat) {
    int m = mat.size(), n = mat[0].size();

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            int top    = (i > 0)     ? mat[i - 1][j] : -1;
            int bottom = (i < m - 1) ? mat[i + 1][j] : -1;
            int left   = (j > 0)     ? mat[i][j - 1] : -1;
            int right  = (j < n - 1) ? mat[i][j + 1] : -1;

            if (mat[i][j] > top && mat[i][j] > bottom && 
                mat[i][j] > left && mat[i][j] > right) {
                return {i, j};
            }
        }
    }
    return {-1, -1};
}

// ============================================================================
// 3. OPTIMAL 1: Binary Search on Rows (Find Max in Col)
// Halves rows at each iteration; best when m > n.
// Time: O(n * log m) | Space: O(1)
// ============================================================================
vector<int> findPeakGrid_BSRows(const vector<vector<int>>& mat) {
    int m = mat.size(), n = mat[0].size();
    int low = 0, high = m - 1;

    while (low <= high) {
        int row = (low + high) / 2;

        // Find column index of the maximum element in this row
        int col = 0;
        int max_val = -1;
        for (int j = 0; j < n; j++) {
            if (mat[row][j] > max_val) {
                max_val = mat[row][j];
                col = j;
            }
        }

        // Horizontal neighbors are already smaller because max_val is max of row
        int upper = (row != 0)     ? mat[row - 1][col] : -1;
        int lower = (row != m - 1) ? mat[row + 1][col] : -1;

        if (mat[row][col] > upper && mat[row][col] > lower) {
            return {row, col};
        } else if (mat[row][col] < upper) {
            high = row - 1; // Upper neighbor is larger, peak lies in upper half
        } else {
            low = row + 1;  // Lower neighbor is larger, peak lies in lower half
        }
    }
    return {-1, -1};
}

// ============================================================================
// 4. OPTIMAL 2: Binary Search on Columns (Find Max in Row)
// Halves columns at each iteration; best when n > m.
// Time: O(m * log n) | Space: O(1)
// ============================================================================
vector<int> findPeakGrid_BSCols(const vector<vector<int>>& mat) {
    int m = mat.size(), n = mat[0].size();
    int low = 0, high = n - 1;

    while (low <= high) {
        int col = (low + high) / 2;

        // Find row index of the maximum element in this column
        int row = 0;
        int max_val = -1;
        for (int i = 0; i < m; i++) {
            if (mat[i][col] > max_val) {
                max_val = mat[i][col];
                row = i;
            }
        }

        // Vertical neighbors are already smaller because max_val is max of column
        int left  = (col != 0)     ? mat[row][col - 1] : -1;
        int right = (col != n - 1) ? mat[row][col + 1] : -1;

        if (mat[row][col] > left && mat[row][col] > right) {
            return {row, col};
        } else if (mat[row][col] < left) {
            high = col - 1; // Left neighbor is larger, peak lies in left half
        } else {
            low = col + 1;  // Right neighbor is larger, peak lies in right half
        }
    }
    return {-1, -1};
}

int main() {
    vector<vector<int>> mat = {
        {10, 20, 15},
        {21, 30, 14},
        {7,  16, 32}
    };

    vector<int> p1 = findPeakGrid_Brute(mat);
    vector<int> p2 = findPeakGrid_Better(mat);
    vector<int> p3 = findPeakGrid_BSRows(mat);
    vector<int> p4 = findPeakGrid_BSCols(mat);

    cout << "1. Brute Force (Global Max)     : [" << p1[0] << ", " << p1[1] << "]\n";
    cout << "2. Better (Check 4 Neighbors)   : [" << p2[0] << ", " << p2[1] << "]\n";
    cout << "3. Optimal 1 (BS on Rows)       : [" << p3[0] << ", " << p3[1] << "]\n";
    cout << "4. Optimal 2 (BS on Columns)    : [" << p4[0] << ", " << p4[1] << "]\n";

    return 0;
}