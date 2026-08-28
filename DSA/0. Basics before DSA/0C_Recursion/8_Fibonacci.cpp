#include <iostream>

using namespace std;

// ============================================================================
// APPROACH 1: Naive Recursive (Tree Recursion)
// Time Complexity: O(2^N) | Space Complexity: O(N) call stack
// ============================================================================
int fibonacciRecursive(int n)
{
    // Base Cases: F(0) = 0, F(1) = 1
    if (n <= 1) return n;

    // Two recursive calls (creates a binary recursion tree)
    return fibonacciRecursive(n - 1) + fibonacciRecursive(n - 2);
}

// ============================================================================
// APPROACH 2: Iterative Space-Optimized (Best for Production/LeetCode 509)
// Time Complexity: O(N) | Space Complexity: O(1) auxiliary space
// ============================================================================
int fibonacciIterative(int n)
{
    if (n <= 1) return n;

    int prev2 = 0; // F(0)
    int prev1 = 1; // F(1)
    int current = 0;

    for (int i = 2; i <= n; i++)
    {
        current = prev1 + prev2;
        prev2 = prev1;
        prev1 = current;
    }

    return current;
}

int main()
{
    int num;
    cout << "Enter position (N): ";
    if (cin >> num)
    {
        if (num < 0)
        {
            cout << "Fibonacci sequence is not defined for negative indices.\n";
        }
        else
        {
            cout << "\n----------------------------------------\n";
            cout << "1. Iterative O(N) : F(" << num << ") = " << fibonacciIterative(num) << "\n";
            cout << "2. Recursive O(2^N): F(" << num << ") = " << fibonacciRecursive(num) << "\n";
            cout << "----------------------------------------\n";
        }
    }
    return 0;
}

/* 
  =============================================================================
  REVISION NOTES: Fibonacci Number (LeetCode 509)
  =============================================================================

  1. FIBONACCI DEFINITION (0-indexed):
     - F(0) = 0
     - F(1) = 1
     - F(N) = F(N - 1) + F(N - 2) for N >= 2

  2. RECURSION TREE & OVERLAPPING SUBPROBLEMS:
     - Naive recursion evaluates duplicate branches multiple times.
       Example for F(4):
                          F(4)
                        /      \
                     F(3)      F(2)
                    /   \      /   \
                 F(2)   F(1) F(1)  F(0)
                /   \
              F(1)  F(0)

  3. COMPLEXITY COMPARISON:
     - Naive Recursive : Time O(2^N), Space O(N) stack depth[cite: 10]
     - Iterative Loop  : Time O(N),   Space O(1)[cite: 10]
     - Dynamic Prog.   : Time O(N),   Space O(N) or O(1)
  =============================================================================
*/