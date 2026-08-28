#include <iostream>

using namespace std;

// ============================================================================
// APPROACH 1: Standard Direct Recursion (Prints on the way down)
// Time Complexity: O(N) | Space Complexity: O(N) call stack
// ============================================================================
void funcDirect(int n)
{
    // Base Case: Stop when n goes below 1
    if (n < 1) return;

    // Print immediately before recursing
    cout << n << " ";

    // Recursive Call: Move downwards towards 1
    funcDirect(n - 1);
}

// ============================================================================
// APPROACH 2: Backtracking Recursion (Prints on the way up during unwinding)
// Time Complexity: O(N) | Space Complexity: O(N) call stack
// ============================================================================
void funcBacktracking(int i, int n)
{
    // Base Case: Stop when i exceeds n
    if (i > n) return;

    // Recurse deeper first (counting up to n)
    funcBacktracking(i + 1, n);

    // Print during the stack unwinding phase (prints N down to 1)
    cout << i << " ";
}

int main()
{
    int n;
    cout << "Enter N: ";
    if (cin >> n)
    {
        cout << "\n----------------------------------------\n";
        cout << "Direct Recursion    (N to 1): ";
        funcDirect(n);
        cout << "\n";

        cout << "Backtracking        (N to 1): ";
        funcBacktracking(1, n);
        cout << "\n----------------------------------------\n";
    }
    return 0;
}

/* 
  =============================================================================
  REVISION NOTES: Print N to 1 Using Recursion & Backtracking
  =============================================================================

  1. DIRECT RECURSION (N to 1):
     - Action happens BEFORE the recursive call.
     - Decrements `n` on each call until `n < 1`.

  2. BACKTRACKING RECURSION (N to 1):
     - Action happens AFTER the recursive call (during stack unwinding).
     - Requires 2 parameters (`i` and `n`) to count up to `n` first so the 
       unwinding phase prints in descending order (N down to 1).

  3. COMPLEXITY:
     - Time Complexity:  O(N) -> Exactly N function calls executed.
     - Space Complexity: O(N) -> Maximum stack depth of N call frames.
  =============================================================================
*/