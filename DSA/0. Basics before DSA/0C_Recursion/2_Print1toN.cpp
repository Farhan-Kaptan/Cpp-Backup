#include <iostream>

using namespace std;

// ============================================================================
// APPROACH 1: Global/Static Variable (Your Original Approach - Cleaned)
// Time Complexity: O(N) | Space Complexity: O(N) call stack
// ============================================================================
int global_i = 1;

void funcOriginal(int n)
{
    // Base Case Check First
    if (global_i > n) return;

    cout << global_i << " ";
    global_i++;
    funcOriginal(n); // Recursive Call
}

// ============================================================================
// APPROACH 2: Clean Recursion (Passing 'i' as a Parameter)
// Time Complexity: O(N) | Space Complexity: O(N) call stack
// ============================================================================
void funcClean(int i, int n)
{
    // Base Case: Stop when current count exceeds n
    if (i > n) return;

    cout << i << " ";
    
    // Recursive Call: Move to the next number
    funcClean(i + 1, n);
}

// ============================================================================
// APPROACH 3: Backtracking (Prints 1 to N using unwinding)
// Time Complexity: O(N) | Space Complexity: O(N) call stack
// ============================================================================
void funcBacktracking(int i, int n)
{
    // Base Case
    if (i < 1) return;

    // Head Recursion: Go down to 1 first
    funcBacktracking(i - 1, n);

    // Print while returning (unwinding stack)
    cout << i << " ";
}

int main()
{
    int n;
    cout << "Enter N : ";
    if (cin >> n)
    {
        cout << "\n----------------------------------------\n";
        cout << "Parameter-based Recursion (1 to " << n << "): ";
        funcClean(1, n);
        cout << "\n";

        cout << "Backtracking Recursion    (1 to " << n << "): ";
        funcBacktracking(n, n);
        cout << "\n----------------------------------------\n";
    }
    return 0;
}

/* 
  =============================================================================
  REVISION NOTES: Print 1 to N Using Recursion
  =============================================================================

  1. BASE CASE FIRST:
     - Always place your stopping condition (`if (i > n) return;`) at the top 
       of the recursive function to handle edge cases like n <= 0.

  2. AVOID GLOBAL VARIABLES IN RECURSION:
     - Global variables retain state across multiple function calls.
     - Pass changing values as arguments (e.g., `funcClean(i + 1, n)`) to keep
       functions modular and clean.

  3. FORWARD RECURSION VS BACKTRACKING:
     - Forward (`i + 1`): Prints before making the recursive call.
     - Backtracking (`i - 1`): Recurses deep down to 1 first, then prints on the 
       way back up as function calls return.

  4. COMPLEXITY:
     - Time Complexity:  O(N) -> Calls function N times.
     - Space Complexity: O(N) -> Due to N function frames in the call stack.
  =============================================================================
*/