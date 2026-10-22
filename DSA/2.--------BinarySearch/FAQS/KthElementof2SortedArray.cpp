// Solves K-th Element of Two Sorted Arrays (GFG / LeetCode variation)
// 1. Two-Pointer Merging Counter: O(k) Time | O(1) Space
// 2. Binary Search Partitioning : O(log(min(m, n))) Time | O(1) Space
#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

// 1. TWO-POINTER MERGE SIMULATION
// Time Complexity: O(k) | Space Complexity: O(1)
int kthElement_TwoPointers(vector<int> &a, vector<int> &b, int k) {
    int m = a.size(), n = b.size();
    int cnt = 0;
    int i = 0, j = 0;
    int picked = -1;

    while (i < m && j < n) {
        if (a[i] <= b[j]) picked = a[i++];
        else picked = b[j++];
        cnt++;
        if (cnt == k) return picked;
    }

    while (i < m) {
        cnt++;
        if (cnt == k) return a[i];
        i++;
    }

    while (j < n) {
        cnt++;
        if (cnt == k) return b[j];
        j++;
    }

    return -1;
}

// 2. OPTIMAL BINARY SEARCH PARTITIONING
// Time Complexity: O(log(min(m, n))) | Space Complexity: O(1)
int kthElement_BinarySearch(vector<int> &a, vector<int> &b, int k) {
    int m = a.size();
    int n = b.size();

    // Always run binary search on the smaller array
    if (m > n) return kthElement_BinarySearch(b, a, k);

    int low = max(0, k - n);
    int high = min(k, m);

    while (low <= high) {
        int mid1 = (low + high) / 2;
        int mid2 = k - mid1;

        int l1 = INT_MIN, l2 = INT_MIN;
        int r1 = INT_MAX, r2 = INT_MAX;

        if (mid1 - 1 >= 0) l1 = a[mid1 - 1];
        if (mid2 - 1 >= 0) l2 = b[mid2 - 1];
        if (mid1 < m)     r1 = a[mid1];
        if (mid2 < n)     r2 = b[mid2];

        if (l1 > r2) {
            high = mid1 - 1; // Pick fewer elements from a
        } else if (l2 > r1) {
            low = mid1 + 1;  // Pick more elements from a
        } else {
            return max(l1, l2); // Valid cut: kth element is the max of the left partition
        }
    }

    return -1;
}

int main() {
    vector<int> a = {2, 3, 6, 7, 9};
    vector<int> b = {1, 4, 8, 10};
    int k = 5;

    cout << "Array a: [2, 3, 6, 7, 9]\n";
    cout << "Array b: [1, 4, 8, 10]\n";
    cout << "k = " << k << "\n\n";

    int ans_tp = kthElement_TwoPointers(a, b, k);
    int ans_bs = kthElement_BinarySearch(a, b, k);

    cout << "k-th Element (Two Pointers) : " << ans_tp << "\n";
    cout << "k-th Element (Binary Search): " << ans_bs << "\n";

    return 0;
}