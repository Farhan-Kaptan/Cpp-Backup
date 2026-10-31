// Solves Search a 2D Matrix (LeetCode 74)
// 1. User Approach Fixed: 2-Pass Binary Search (Row then Col) - O(log m + log n)
// 2. Standard Optimal Approach: 1-Pass Binary Search (Virtual 1D Array) - O(log(m * n))
#include <iostream>
#include <vector>

using namespace std;

// 1. USER APPROACH (FIXED)
// Time Complexity: O(log m + log n) | Space Complexity: O(1)
bool searchMatrix_TwoPass(vector<vector<int>>& matrix, int target) {
    int m = matrix.size();
    int n = matrix[0].size();
    int low1 = 0, high1 = m - 1;
    int mid1 = 0;

    // Search for candidate row
    while (low1 <= high1) {
        mid1 = (low1 + high1) / 2;
        if (matrix[mid1][0] <= target && target <= matrix[mid1][n - 1]) {
            break; // Target must be in this row if it exists
        } else if (matrix[mid1][0] > target) {
            high1 = mid1 - 1;
        } else {
            low1 = mid1 + 1;
        }
    }

    // Bug fix: If row was not found within range, target is not in matrix
    if (low1 > high1) return false;

    // Search inside the chosen row
    int low2 = 0, high2 = n - 1;
    while (low2 <= high2) {
        int mid2 = (low2 + high2) / 2;
        if (matrix[mid1][mid2] == target) return true;
        else if (matrix[mid1][mid2] > target) high2 = mid2 - 1;
        else low2 = mid2 + 1;
    }

    return false;
}

// 2. STANDARD OPTIMAL: Single-Pass Virtual 1D Binary Search
// Time Complexity: O(log(m * n)) | Space Complexity: O(1)
bool searchMatrix_SinglePass(vector<vector<int>>& matrix, int target) {
    int m = matrix.size();
    int n = matrix[0].size();
    int low = 0, high = (m * n) - 1;

    while (low <= high) {
        int mid = (low + high) / 2;
        int row = mid / n;
        int col = mid % n;

        if (matrix[row][col] == target) {
            return true;
        } else if (matrix[row][col] > target) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    return false;
}

int main() {
    vector<vector<int>> matrix = {
        {1,  3,  5,  7},
        {10, 11, 16, 20},
        {23, 30, 34, 60}
    };

    int target1 = 3;
    int target2 = 13;

    cout << "Search 3 (Two-Pass)   : " << (searchMatrix_TwoPass(matrix, target1) ? "true" : "false") << "\n";
    cout << "Search 3 (Single-Pass): " << (searchMatrix_SinglePass(matrix, target1) ? "true" : "false") << "\n\n";

    cout << "Search 13 (Two-Pass)   : " << (searchMatrix_TwoPass(matrix, target2) ? "true" : "false") << "\n";
    cout << "Search 13 (Single-Pass): " << (searchMatrix_SinglePass(matrix, target2) ? "true" : "false") << "\n";

    return 0;
}