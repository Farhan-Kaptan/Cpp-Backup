// Solves Print All Subsequences / Power Set (LeetCode 78 variation)
// 1. Approach 1: Iterative Bit Manipulation (Power Set) - O(n * 2^n) Time | O(1) Aux Space
// 2. Approach 2: Recursive Backtracking (Pick / Not-Pick) - O(n * 2^n) Time | O(n) Stack Space
#include <iostream>
#include <vector>

using namespace std;

// ============================================================================
// 1. ITERATIVE APPROACH: Bit Manipulation (Power Set)
// Iterates mask from 0 to (2^n - 1); j-th bit set means include arr[j].
// Time: O(n * 2^n) | Space: O(1) auxiliary space (no recursion stack)
// ============================================================================
void Print_Subsequences_Bitmask(const vector<int>& arr) {
    int n = arr.size();
    int total = 1 << n; // 2^n subsequences
    int cnt = 1;

    for (int mask = 0; mask < total; mask++) {
        cout << cnt++ << ") ";
        for (int j = 0; j < n; j++) {
            if (mask & (1 << j)) {
                cout << arr[j] << " ";
            }
        }
        cout << "\n";
    }
}

// ============================================================================
// 2. RECURSIVE OPTIMAL (USER APPROACH WITH PASS-BY-REFERENCE)
// Uses Pick / Not-Pick backtracking with O(n) stack depth and zero vector copies.
// Time: O(n * 2^n) | Space: O(n) auxiliary space
// ============================================================================
void Print_Subsequences_Rec(const vector<int>& arr, vector<int>& seq, int i, int &cnt) {
    int n = arr.size();
    if (i >= n) {
        cout << cnt++ << ") ";
        for (int it : seq) cout << it << " ";
        cout << "\n";
        return;
    }

    // Choice 1: Pick arr[i]
    seq.push_back(arr[i]);
    Print_Subsequences_Rec(arr, seq, i + 1, cnt);

    // Backtrack & Choice 2: Do not pick arr[i]
    seq.pop_back();
    Print_Subsequences_Rec(arr, seq, i + 1, cnt);
}

int main() {
    int n;
    cout << "Enter the length of array: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter the elements of array: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cout << "\n--- Recursive Subsequences (Pick / Not-Pick) ---\n";
    vector<int> seq;
    int cnt = 1;
    Print_Subsequences_Rec(arr, seq, 0, cnt);

    cout << "\n--- Iterative Subsequences (Bit Manipulation) ---\n";
    Print_Subsequences_Bitmask(arr);

    return 0;
}