#include <iostream>

using namespace std;

// ============================================================================
// APPROACH 1: Parameterized Void Recursion (Accumulate & Print)
// Time Complexity: O(N) | Space Complexity: O(N) call stack
// ============================================================================
void sumParameterizedPrint(int n, int sum)
{
    // Base Case: Print when count drops below 1
    if (n < 1)
    {
        cout << sum;
        return;
    }

    // Pass accumulated sum into the next recursive call
    sumParameterizedPrint(n - 1, sum + n);
}

// ============================================================================
// APPROACH 2: Parameterized Return Recursion (Accumulate & Return)
// Time Complexity: O(N) | Space Complexity: O(N) call stack
// ============================================================================
int sumParameterizedReturn(int n, int sum = 0)
{
    // Base Case: Return final accumulated sum
    if (n < 1) return sum;

    // Direct return of next recursive call
    return sumParameterizedReturn(n - 1, sum + n);
}

// ============================================================================
// APPROACH 3: Functional Recursion (N + Sum(N-1)) -> MOST RECOMMENDED
// Time Complexity: O(N) | Space Complexity: O(N) call stack
// ============================================================================
int sumFunctional(int n)
{
    // Base Case: Sum of 0 or negative numbers is 0
    if (n < 1) return 0;

    // Divide and conquer: Current N + sum of rest (N-1)
    return n + sumFunctional(n - 1);
}

int main()
{
    int num;
    cout << "Enter a Number : ";
    if (cin >> num)
    {
        cout << "\n----------------------------------------\n";
        
        cout << "1. Parameterized (Void Print) : The sum of " << num << " is ";
        sumParameterizedPrint(num, 0);
        cout << "\n";

        cout << "2. Parameterized (Return)     : The sum of " << num << " is " 
             << sumParameterizedReturn(num) << "\n";

        cout << "3. Functional Recursion       : The sum of " << num << " is " 
             << sumFunctional(num) << "\n";

        cout << "----------------------------------------\n";
    }
    return 0;
}

/* 
  =============================================================================
  REVISION NOTES: Sum of First N Natural Numbers Using Recursion
  =============================================================================

  1. PARAMETERIZED RECURSION:
     - Uses an extra parameter (`sum`) to carry state forward through each call.
     - Works sequentially like an accumulator in a loop.

  2. FUNCTIONAL RECURSION:
     - Expresses the problem mathematically: f(N) = N + f(N - 1).
     - Does NOT require extra parameters.
     - Solves the problem during stack unwinding.

  3. COMPLEXITY:
     - Time Complexity:  O(N) -> Executes N recursive calls.
     - Space Complexity: O(N) -> Maximum stack depth of N call frames.

  4. MATH SHORTCUT (FOR COMPARISON):
     - Formula: Sum = N * (N + 1) / 2
     - Takes O(1) time and space. Useful to know for competitive programming!
  =============================================================================
*/