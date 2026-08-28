#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

// ============================================================================
// APPROACH 1: Brute Force (Iterates up to N/2)
// Time Complexity: O(N) | Space Complexity: O(1)
// ============================================================================
void FactorsBruteForce(int num)
{
    int n = abs(num); // Use absolute value to handle negative inputs correctly

    if (n == 0)
    {
        cout << "Every non-zero integer is a factor of 0." << endl;
        return;
    }

    cout << "[Brute Force] Factors of " << num << " are: ";
    for (int i = 1; i <= n / 2; i++)
    {
        if (n % i == 0)
        {
            cout << i << ", ";
        }
    }
    cout << n << endl; // Every number is a factor of itself
}

// ============================================================================
// APPROACH 2: Optimized (Iterates up to sqrt(N) using factor pairing)
// Time Complexity: O(sqrt(N) * log(sqrt(N))) | Space Complexity: O(sqrt(N))
// ============================================================================
void FactorsOptimized(int num)
{
    vector<int> factors;
    int n = abs(num);

    if (n == 0)
    {
        cout << "Every non-zero integer is a factor of 0." << endl;
        return;
    }

    // i * i <= n avoids floating point performance overhead from sqrt(n)
    for (int i = 1; i<=round(sqrt(n)); i++)
    {
        if (n % i == 0)
        {
            factors.emplace_back(i);
            if (i != n / i) // Prevents adding duplicate factors for perfect squares
            {
                factors.emplace_back(n / i);
            }
        }
    }

    // Sort stored factors in ascending order
    sort(factors.begin(), factors.end());

    cout << "[Optimized]   Factors of " << num << " are: ";
    for (int x : factors)
    {
        cout << x << " ";
    }
    cout << endl;
}

int main()
{
    int num;
    cout << "Enter a Number : ";
    if (cin >> num)
    {
        cout << "\n----------------------------------------\n";
        // FactorsBruteForce(num);
        FactorsOptimized(num);
        cout << "----------------------------------------\n";
    }
    return 0;
}

/* 
  =============================================================================
  REVISION NOTES: Finding Factors of a Number
  =============================================================================

  1. ABSOLUTE VALUE (`abs(num)`):
     - Negative inputs cause loop conditions like `i <= num / 2` to fail instantly.
     - Using `abs(num)` ensures the algorithm correctly finds positive factors 
       regardless of the sign.

  2. BRUTE FORCE APPROACH — O(N):
     - Iterates up to `num / 2` since no factor (except the number itself) 
       can be greater than half of the number.

  3. OPTIMIZED APPROACH — O(sqrt(N)):
     - Factors always exist in pairs (e.g., for 36: 1x36, 2x18, 3x12, 4x9, 6x6).
     - By looping only up to sqrt(N), we collect both `i` and `n / i`.
     - `i * i <= n` is preferred over `i <= sqrt(n)` to keep operations strictly
       in integer arithmetic.
     - `if (i != n / i)` ensures perfect squares do not duplicate their square root.

  =============================================================================
*/