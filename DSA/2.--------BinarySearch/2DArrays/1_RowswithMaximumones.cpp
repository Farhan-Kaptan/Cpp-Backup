// 1. GFG: Row with Max 1s (Rows are sorted: all 0s followed by all 1s)
// Approach: Binary Search on each row for first occurrence of 1
// Time Complexity: O(m * log n) | Space Complexity: O(1)
#include <iostream>
#include <vector>

using namespace std;

int rowWithMax1s(vector<vector<int>> &arr) {
    int m = arr.size(), n = arr[0].size();
    int row_index = -1;
    int max_ones = 0;

    for (int i = 0; i < m; i++) {
        int low = 0, high = n - 1;
        int first_index = n;

        // Find lower bound of 1 in sorted row arr[i]
        while (low <= high) {
            int mid = (low + high) / 2;
            if (arr[i][mid] == 1) {
                first_index = mid;
                high = mid - 1; // Look left for an earlier 1
            } else {
                low = mid + 1;
            }
        }

        int count_ones = n - first_index;
        if (count_ones > max_ones) {
            max_ones = count_ones;
            row_index = i;
        }
    }
    return row_index;
}

// 1B. GFG ALTERNATIVE: Staircase / Top-Right Pointer Method
// Time Complexity: O(m + n) | Space Complexity: O(1)
int rowWithMax1s_Staircase(vector<vector<int>> &arr) {
    int m = arr.size(), n = arr[0].size();
    int row_index = -1;
    int j = n - 1; // Start at top-right corner

    for (int i = 0; i < m; i++) {
        // Move left as long as we keep seeing 1s
        while (j >= 0 && arr[i][j] == 1) {
            j--;
            row_index = i; // This row has more 1s than any previous row
        }
    }
    return row_index;
}

// 2. LeetCode 2643: Row And Maximum Ones (Rows are UNSORTED)
// Time Complexity: O(m * n) | Space Complexity: O(1)
vector<int> rowAndMaximumOnes(vector<vector<int>>& mat) {
    int max_cnt = 0, row_index = 0;
    int row = mat.size(), col = mat[0].size();

    for (int i = 0; i < row; i++) {
        int cnt = 0;
        for (int j = 0; j < col; j++) {
            if (mat[i][j] == 1) cnt++;
        }
        if (cnt > max_cnt) {
            max_cnt = cnt;
            row_index = i;
        }
    }
    return {row_index, max_cnt};
}

int main() {
    // Test Case for Sorted Rows (GFG)
    vector<vector<int>> sorted_mat = {
        {0, 1, 1, 1},
        {0, 0, 1, 1},
        {1, 1, 1, 1},
        {0, 0, 0, 0}
    };

    cout << "GFG Row with max 1s (Binary Search O(m log n)): " << rowWithMax1s(sorted_mat) << "\n";
    cout << "GFG Row with max 1s (Staircase O(m + n))       : " << rowWithMax1s_Staircase(sorted_mat) << "\n\n";

    // Test Case for Unsorted Rows (LeetCode 2643)
    vector<vector<int>> unsorted_mat = {
        {1, 0, 1},
        {0, 0, 0},
        {1, 1, 0}
    };

    vector<int> res = rowAndMaximumOnes(unsorted_mat);
    cout << "LC 2643 [Row Index, Max Ones]: [" << res[0] << ", " << res[1] << "]\n";

    return 0;
}