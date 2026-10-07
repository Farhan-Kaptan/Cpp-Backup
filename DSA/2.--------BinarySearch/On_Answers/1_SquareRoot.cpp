// Solves Sqrt(x) (LeetCode 69) using Linear Scan O(sqrt(X)), Full-Range Binary Search O(log X), and Halved-Range Binary Search O(log(X/2)).
#include <iostream>

using namespace std;

// 1. USER ATTEMPT: Linear Scan
// Time Complexity: O(sqrt(X)) | Space Complexity: O(1) auxiliary space
int mySqrt_Linear(int x) {
        int sqrt_ans = 0;
        for(int i = 1; (long)i * i <= x; i++)
        {
            sqrt_ans = i;
        }
        return sqrt_ans;
}

// 2. USER OPTIMAL: Full-Range Binary Search on Answer Space [1, x]
// Time Complexity: O(log X) | Space Complexity: O(1) auxiliary space
int mySqrt_BinarySearchFull(int x) {
    int ans = 0;
    int low = 1, high = x;
    while(low <= high)
    {
        int mid = low + (high - low) / 2;
        if((long)mid * mid <= x)
        {
            ans = mid;
            low = mid + 1;
        }
        else
          high = mid - 1;
    }
    return ans;
}

// 3. USER OPTIMAL (Optimized Search Space): Halved-Range Binary Search on [1, x/2]
// Time Complexity: O(log(X/2)) ≈ O(log X) | Space Complexity: O(1) auxiliary space
int mySqrt_BinarySearchHalved(int x) {
        if(x <= 1) return x;
        int ans = 0;
        int low = 1, high = x / 2;
        while(low <= high)
        {
            int mid = low + (high - low) / 2;
            if((long)mid * mid <= x)
            {
                ans = mid;
                low = mid + 1;
            }
            else
              high = mid - 1;
        }
        return ans;
}

int main() {
    int x;
    cout << "Enter a non-negative integer x: ";
    cin >> x;

    if (x < 0) {
        cout << "Square root of negative number is not defined in real numbers.\n";
        return 0;
    }

    int res1 = mySqrt_Linear(x);
    int res2 = mySqrt_BinarySearchFull(x);
    int res3 = mySqrt_BinarySearchHalved(x);

    cout << "\nSquare root floor (Linear Scan)         : " << res1 << "\n";
    cout << "Square root floor (Full-Range BS)       : " << res2 << "\n";
    cout << "Square root floor (Halved-Range BS)     : " << res3 << "\n";

    return 0;
}

/* 
  =============================================================================
  SQRT(X) - BINARY SEARCH ON ANSWER: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM DEFINITION:
     - Given a non-negative integer x, return the square root of x rounded down
       to the nearest integer (floor(sqrt(x))).
     - Must not use any built-in exponent or sqrt functions.

  2. SEARCH SPACE & MONOTONICITY:
     - The answer space is bounded within [1, x].
     - The predicate function `f(k) = (k * k <= x)` is strictly monotonic:
       it evaluates to true for all k <= floor(sqrt(x)), and false for all k > floor(sqrt(x)).
     - This monotonic behavior makes Binary Search on Answer directly applicable.

  3. BOUND REDUCTION:
     - For x = 0 and x = 1, sqrt(x) = x.
     - For any integer x >= 4, sqrt(x) <= x / 2.
     - Hence, checking `x <= 1` upfront allows setting `high = x / 2`, safely trimming
       the initial search space in half.

  4. OVERFLOW PREVENTION:
     - Evaluating `mid * mid` can exceed 2^31 - 1 (INT_MAX) when mid > 46,340.
     - Explicitly casting `(long)mid * mid` or using `1LL * mid * mid` prevents
       signed 32-bit integer overflow.

  5. COMPLEXITY:
     - Linear Scan: Time: O(sqrt(X)), Space: O(1) auxiliary space.
     - Full-Range BS: Time: O(log X), Space: O(1) auxiliary space.
     - Halved-Range BS: Time: O(log(X/2)) ≈ O(log X), Space: O(1) auxiliary space.
  =============================================================================
*/