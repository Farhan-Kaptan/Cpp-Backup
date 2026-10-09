// Solves Nth Root of a Number using Binary Search on Answer Space [1, M].
#include <iostream>
#include <cmath>

using namespace std;

// 1. USER ATTEMPT: Binary Search using pow()
// Time Complexity: O(log M * log N) | Space Complexity: O(1)
// Note: Prone to floating-point imprecision and huge double/integer overflows.
int NthRoot_User(int N, int M) {
    int low = 0, high = M;
    while(low <= high)
    {
      int mid = (low + high) / 2;
      if(pow(mid, N) == M)
        return mid;
      else if (pow(mid, N) < M)
        low = mid + 1;
      else
        high = mid - 1;
    }
    return -1;
}

// Helper function: Calculates mid^N with early overflow abort.
// Returns:
//   1 if mid^N == M
//   0 if mid^N < M
//   2 if mid^N > M
int checkPower(int mid, int n, int m) {
    long long ans = 1;
    for (int i = 1; i <= n; i++) {
        ans = ans * mid;
        if (ans > m) return 2; // Exceeded M early, prevents overflow
    }
    if (ans == m) return 1;
    return 0;
}

// 2. STANDARD OPTIMAL APPROACH: Binary Search with Overflow-Safe Iterative Power Helper
// Time Complexity: O(N * log M) | Space Complexity: O(1) auxiliary space
int NthRoot_StandardOptimal(int n, int m) {
    int low = 1, high = m;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        int status = checkPower(mid, n, m);

        if (status == 1) {
            return mid;
        } else if (status == 0) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return -1;
}

int main() {
    int n, m;
    cout << "Enter root N: ";
    cin >> n;
    cout << "Enter number M: ";
    cin >> m;

    if (n <= 0 || m < 0) {
        cout << "Invalid input values.\n";
        return 0;
    }

    int res_user = NthRoot_User(n, m);
    int res_std  = NthRoot_StandardOptimal(n, m);

    cout << "\nNth Root (User Approach)     : " << res_user << "\n";
    cout << "Nth Root (Standard Optimal)  : " << res_std << "\n";

    return 0;
}

/* 
  =============================================================================
  NTH ROOT OF AN INTEGER: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM STATEMENT:
     - Given two positive integers N and M, find an integer `ans` such that
       ans^N == M. If no such integer exists, return -1.

  2. THE OVERFLOW TRAP:
     - Computing `mid^N` directly will exceed 64-bit integer limits (long long)
       very quickly even for small values of mid when N >= 10.
     - Never use `pow(mid, n)` for strict equality checks in integer problems:
       floating-point inaccuracies will fail platform test cases.

  3. THREE-STATE HELPER FUNCTION:
     - Multiply `mid` by itself in a loop up to `N` times.
     - As soon as the running product exceeds `M`, immediately break/return 2.
     - This guarantees the accumulator never exceeds `M * mid` and stays well
       within primitive type boundaries.

  4. COMPLEXITY:
     - Time Complexity: O(N * log M) — The search space of size M is halved
       log M times, and each step runs an O(N) multiplication check.
     - Space Complexity: O(1) auxiliary space.
  =============================================================================
*/`