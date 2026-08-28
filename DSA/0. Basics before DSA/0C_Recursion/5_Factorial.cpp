#include <iostream>

using namespace std;

// ============================================================================
// APPROACH 1: Recursive Factorial
// Time Complexity: O(N) | Space Complexity: O(N) call stack
// ============================================================================
long long FactorialRecursive(int n)
{
    // Base Case: 0! = 1, 1! = 1
    if (n <= 1) return 1;

    // Functional recursion step
    return n * FactorialRecursive(n - 1);
}

// ============================================================================
// APPROACH 2: Iterative Factorial (Saves call stack space)
// Time Complexity: O(N) | Space Complexity: O(1)
// ============================================================================
long long FactorialIterative(int n)
{
    if (n <= 1) return 1;

    long long fact = 1;
    for (int i = 2; i <= n; i++)
    {
        fact *= i;
    }
    return fact;
}

int main()
{
    int num;
    cout << "Enter any Number : ";
    if (cin >> num)
    {
        if (num < 0)
        {
            cout << "Factorial is not defined for negative numbers." << endl;
        }
        else
        {
            cout << "\n----------------------------------------\n";
            cout << "Recursive Factorial of " << num << " is " << FactorialRecursive(num) << endl;
            cout << "Iterative Factorial of " << num << " is " << FactorialIterative(num) << endl;
            cout << "----------------------------------------\n";
        }
    }
    return 0;
}

/* 
  =============================================================================
  REVISION NOTES: Factorial of a Number
  =============================================================================

  1. MATHEMATICAL DEFINITION:
     - 0! = 1 (by definition)
     - N! = N * (N - 1) * (N - 2) * ... * 1

  2. DATA TYPE OVERFLOW:
     - `int` holds up to 12! (479,001,600).
     - `long long` holds up to 20! (2,432,902,008,176,640,000).
     - For N > 20, BigInt implementation or custom array multiplication is required.

  3. RECURSION VS ITERATION:
     - Recursive: Time O(N), Space O(N) due to function call stack.
     - Iterative: Time O(N), Space O(1) constant auxiliary space.
  =============================================================================
*/