#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

// ============================================================================
// APPROACH 1: Forward Brute Force
// Time Complexity: O(min(a, b)) | Space Complexity: O(1)
// ============================================================================
int GCD(int num1, int num2)
{
    num1 = abs(num1);
    num2 = abs(num2);
    int gcd = 1;

    for (int i = 1; i <= num1 && i <= num2; i++)
    {
        if (num1 % i == 0 && num2 % i == 0)
            gcd = i;
    }
    return gcd;
}

// ============================================================================
// APPROACH 2: Reverse Brute Force
// Time Complexity: O(min(a, b)) worst-case | Space Complexity: O(1)
// ============================================================================
int GCD1(int num1, int num2)
{
    num1 = abs(num1);
    num2 = abs(num2);

    for (int i = min(num1, num2); i > 0; i--)
    {
        if (num1 % i == 0 && num2 % i == 0)
        {
            return i;
        }
    }
    return 0; // Triggered if both inputs are 0
}

// ============================================================================
// APPROACH 3: Euclidean Algorithm (Optimal)
// Time Complexity: O(log(min(a, b))) | Space Complexity: O(1)
// ============================================================================
int GCDOptimal(int num1, int num2)
{
    num1 = abs(num1);
    num2 = abs(num2);

    while (num1 != 0 && num2 != 0)
    {
        if (num1 > num2)
            num1 = num1 % num2;
        else
            num2 = num2 % num1;
    }

    return (num1 == 0) ? num2 : num1;
}

int main()
{
    int n1, n2;
    cout << "Enter any Two Numbers : ";
    if (cin >> n1 >> n2)
    {
        cout << "\n----------------------------------------\n";
        cout << "Forward Brute Force GCD: " << GCD(n1, n2) << endl;
        cout << "Reverse Brute Force GCD: " << GCD1(n1, n2) << endl;
        cout << "Optimal Euclidean GCD  : " << GCDOptimal(n1, n2) << endl;
        cout << "----------------------------------------\n";
    }
    return 0;
}

/* 
  =============================================================================
  REVISION NOTES: Greatest Common Divisor (GCD)
  =============================================================================

  1. EUCLIDEAN ALGORITHM PRINCIPLE:
     - gcd(a, b) = gcd(a % b, b) where a > b.
     - Replacing subtraction with modulo reduces time complexity drastically.

  2. TIME COMPLEXITIES:
     - Naive Forward:  O(min(a, b)) -> Checks all numbers from 1 to min(a, b).
     - Reverse Search: O(min(a, b)) worst-case, but breaks on first hit.
     - Euclidean:      O(log(min(a, b))) -> Logarithmic reduction, ideal for 
                       large inputs.

  3. EDGE CASES TO WATCH:
     - Negative Numbers: Always wrap inputs with `abs()` to prevent loop breaking
       or invalid modulo behavior.
     - Zero Inputs: gcd(X, 0) = |X|.
  =============================================================================
*/