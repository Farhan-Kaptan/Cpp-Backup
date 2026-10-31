// Solves Search a 2D Matrix II (LeetCode 240)
// Complete hierarchy: Brute Force -> Better (Row BS) -> Divide & Conquer -> Optimal (Staircase)
#include <iostream>
#include <vector>

using namespace std;

// ============================================================================
// 1. BRUTE FORCE: Linear scan over all elements
// Time: O(m * n) | Space: O(1)
// ============================================================================
bool searchMatrix_Brute(const vector<vector<int>>& matrix, int target) {
    int m = matrix.size(), n = matrix[0].size();
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (matrix[i][j] == target) return true;
        }
    }
    return false;
}

// ============================================================================
// 2. BETTER: Binary Search on each candidate row
// Time: O(m * log n) | Space: O(1)
// ============================================================================
bool searchMatrix_RowBinarySearch(const vector<vector<int>>& matrix, int target) {
    int m = matrix.size(), n = matrix[0].size();
    for (int i = 0; i < m; i++) {
        // Only search rows where target can actually exist
        if (matrix[i][0] <= target && target <= matrix[i][n - 1]) {
            int low = 0, high = n - 1;
            while (low <= high) {
                int mid = (low + high) / 2;
                if (matrix[i][mid] == target) return true;
                else if (matrix[i][mid] > target) high = mid - 1;
                else low = mid + 1;
            }
        }
    }
    return false;
}

// ============================================================================
// 3. USER APPROACH: Recursive Binary Range Elimination (Divide & Conquer)
// Time: O(m * log n) worst-case | Space: O(log m) call stack
// ============================================================================
bool searchhelper(const vector<vector<int>>& matrix, int low1, int high1, int target) {
    int m = matrix.size(), n = matrix[0].size();
    while (low1 <= high1) {
        int mid1 = (low1 + high1) / 2;
        if (matrix[mid1][0] <= target && target <= matrix[mid1][n - 1]) {
            // Binary search on this row
            int low2 = 0, high2 = n - 1;
            while (low2 <= high2) {
                int mid2 = (low2 + high2) / 2;
                if (matrix[mid1][mid2] == target) return true;
                else if (matrix[mid1][mid2] > target) high2 = mid2 - 1;
                else low2 = mid2 + 1;
            }
            // Branch to adjacent valid halves
            if (mid1 != 0 && matrix[mid1 - 1][0] <= target && target <= matrix[mid1 - 1][n - 1]) {
                if (searchhelper(matrix, low1, mid1 - 1, target)) return true;
            }
            if (mid1 < m - 1 && matrix[mid1 + 1][0] <= target && target <= matrix[mid1 + 1][n - 1]) {
                if (searchhelper(matrix, mid1 + 1, high1, target)) return true;
            }
            break;
        } else if (matrix[mid1][0] > target) {
            high1 = mid1 - 1;
        } else {
            low1 = mid1 + 1;
        }
    }
    return false;
}

bool searchMatrix_UserRecursive(const vector<vector<int>>& matrix, int target) {
    return searchhelper(matrix, 0, matrix.size() - 1, target);
}

// ============================================================================
// 4. OPTIMAL (USER & STANDARD): Staircase / Top-Right Pointer Elimination
// Time: O(m + n) | Space: O(1)
// ============================================================================
bool searchMatrix_Optimal(const vector<vector<int>>& matrix, int target) {
    int m = matrix.size(), n = matrix[0].size();
    int row = 0, col = n - 1; // Start at top-right corner

    while (row < m && col >= 0) {
        if (matrix[row][col] == target) {
            return true;
        } else if (matrix[row][col] > target) {
            col--; // All elements down this column are > target -> discard column
        } else {
            row++; // All elements to the left in this row are < target -> discard row
        }
    }
    return false;
}

int main() {
    vector<vector<int>> matrix = {
        {1,   4,  7, 11, 15},
        {2,   5,  8, 12, 19},
        {3,   6,  9, 16, 22},
        {10, 13, 14, 17, 24},
        {18, 21, 23, 26, 30}
    };

    int target = 5;

    cout << "Brute Force O(m * n)      : " << (searchMatrix_Brute(matrix, target) ? "Found" : "Not Found") << "\n";
    cout << "Better (Row BS) O(m log n): " << (searchMatrix_RowBinarySearch(matrix, target) ? "Found" : "Not Found") << "\n";
    cout << "User Recursive O(m log n) : " << (searchMatrix_UserRecursive(matrix, target) ? "Found" : "Not Found") << "\n";
    cout << "Optimal Staircase O(m + n): " << (searchMatrix_Optimal(matrix, target) ? "Found" : "Not Found") << "\n";

    return 0;
}