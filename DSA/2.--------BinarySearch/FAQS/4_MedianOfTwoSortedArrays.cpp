// Solves Median of Two Sorted Arrays (LeetCode 4)
// Time Complexity: O(log(min(m, n))) | Space Complexity: O(1)
#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

/*
    Finds the median by simulating the merge process
    only until the middle position is reached.
    */
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        int m = nums2.size();
 
        // These pointers track the next unused value in each array.
        int i = 0;
        int j = 0;
 
        // previous and current store the last two picked values.
        int previous = 0;
        int current = 0;
 
        // Only positions up to the middle can affect the median.
        int middle = (n + m) / 2;
 
        for (int count = 0; count <= middle; count++) {
            previous = current;
 
            // If both arrays still have values, choose the smaller one.
            if (i < n && j < m) {
                // nums1 is chosen when it has the smaller current value.
                if (nums1[i] <= nums2[j]) {
                    current = nums1[i];
                    i++;
                } else {
                    // nums2 is chosen because its current value is smaller.
                    current = nums2[j];
                    j++;
                }
            } else if (i < n) {
                // nums2 is finished, so the next value must come from nums1.
                current = nums1[i];
                i++;
            } else {
                // nums1 is finished, so the next value must come from nums2.
                current = nums2[j];
                j++;
            }
        }
 
        // If total is odd, current is the exact middle value.
        if ((n + m) % 2 == 1) {
            return current;
        } else {
            // If total is even, previous and current are the two middles.
            return ((double)previous + current) / 2.0;
        }
    }

double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
    int m = nums1.size(), n = nums2.size();
    
    // Always binary search on the smaller array
    if (m > n) return findMedianSortedArrays(nums2, nums1);

    int low = 0, high = m;
    int left = (m + n + 1) / 2;

    while (low <= high) {
        int mid1 = (low + high) / 2;
        int mid2 = left - mid1;

        int l1 = INT_MIN, l2 = INT_MIN;
        int r1 = INT_MAX, r2 = INT_MAX;

        if (mid1 < m)     r1 = nums1[mid1];
        if (mid1 - 1 >= 0) l1 = nums1[mid1 - 1];
        if (mid2 < n)     r2 = nums2[mid2];
        if (mid2 - 1 >= 0) l2 = nums2[mid2 - 1];

        // Correct partition found
        if (l1 <= r2 && l2 <= r1) {
            if ((m + n) % 2 == 1) {
                return max(l1, l2);
            } else {
                return (max(l1, l2) + min(r1, r2)) / 2.0;
            }
        } 
        else if (l1 > r2) {
            high = mid1 - 1; // Take fewer elements from nums1
        } 
        else {
            low = mid1 + 1;  // Take more elements from nums1
        }
    }

    return 0.0;
}

int main() {
    vector<int> nums1 = {1, 3, 8};
    vector<int> nums2 = {7, 9, 10, 11};

    cout << "nums1: [1, 3, 8]\n";
    cout << "nums2: [7, 9, 10, 11]\n";
    cout << "Median: " << findMedianSortedArrays(nums1, nums2) << "\n";

    return 0;
}