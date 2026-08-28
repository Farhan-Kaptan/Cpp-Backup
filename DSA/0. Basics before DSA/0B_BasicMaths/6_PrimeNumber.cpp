#include <iostream>

using namespace std;

// ============================================================================
// APPROACH 1: Brute Force (Iterates up to N / 2)
// Time Complexity: O(N) | Space Complexity: O(1)
// ============================================================================
bool PrimeBruteForce(int num)
{
    if (num <= 1) return false; // 0, 1, and negative numbers are not prime
    if (num == 2) return true;  // 2 is the only even prime

    for (int i = 2; i <= num / 2; i++)
    {
        if (num % i == 0) return false;
    }
    return true;
}

// ============================================================================
// APPROACH 2: Optimized Search (Iterates up to sqrt(N))
// Time Complexity: O(sqrt(N)) | Space Complexity: O(1)
// ============================================================================
bool PrimeOptimized(int num)
{
    if (num <= 1) return false; // Fixed condition (num <= 1 instead of num <= 2)

    // Loop automatically handles num = 2 because 2*2 <= 2 is false!
    for (int i = 2; i * i <= num; i++)
    {
        if (num % i == 0) return false;
    }
    return true;
}

int main()
{
    int number;
    cout << "Enter a Number : ";
    if (cin >> number)
    {
        cout << "\n----------------------------------------\n";
        
        if (PrimeOptimized(number))
            cout << number << " is a Prime Number.\n";
        else
            cout << number << " is NOT a Prime Number.\n";

        cout << "----------------------------------------\n";
    }
    return 0;
}

/* 
  =============================================================================
  REVISION NOTES: Prime Number Checker
  =============================================================================

  1. THE CLASSIC BUG (`num <= 2`):
     - `if (num <= 2) return false;` incorrectly marks 2 as NOT prime.
     - Always use `if (num <= 1) return false;` instead.

  2. WHY `num = 2` WORKS IN THE OPTIMIZED LOOP:
     - For num = 2, the loop condition `i * i <= num` checks `2 * 2 <= 2` (4 <= 2).
     - Since this is false, the loop skips execution and returns `true` directly.

  3. TIME COMPLEXITY:
     - Brute Force: O(N)       -> checks up to N / 2.
     - Optimized:   O(sqrt(N)) -> checks up to sqrt(N) using `i * i <= num`.
  =============================================================================
*/