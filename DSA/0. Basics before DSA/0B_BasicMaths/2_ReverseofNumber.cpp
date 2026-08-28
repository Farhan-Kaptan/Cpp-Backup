
#include <iostream>
#include <climits> // For INT_MAX and INT_MIN

class Solution {
public:
    int reverse(int x) {
        // 1. Always initialize to 0 to avoid garbage values in C++
        // 2. Use 'long long' (64-bit) to safely handle temporary multiplication overflow
        long long reverse = 0; 
        
        while (x != 0) {
            int remainder = x % 10;          // Extract the last digit
            x /= 10;                         // Remove the last digit from x
            reverse = (reverse * 10) + remainder; // Append digit to reversed number
        }
        
        // Check if the reversed integer exceeds 32-bit signed integer limits
        if (reverse > INT_MAX || reverse < INT_MIN) {
            return 0;
        }
        
        return (int)reverse;
    }
};

/* 
  =============================================================================
  REVISION NOTES: LeetCode #7 - Reverse Integer
  =============================================================================
  
  KEY CONCEPTS & BUGS TO REMEMBER:
  ---------------------------------
  1. Garbage Memory:
     Never leave accumulator variables uninitialized (`int reverse;`). Always start at 0.

  2. Integer Overflow:
     32-bit `int` limits: [-2,147,483,648 to 2,147,483,647] (INT_MIN to INT_MAX).
     Reversing numbers like `1,534,236,469` causes `reverse * 10` to cross 2.14 billion.
     
  3. Solution Strategy:
     - Use `long long` for `reverse` so the math doesn't cause a runtime crash.
     - At the end, check `if (reverse > INT_MAX || reverse < INT_MIN) return 0;`.

  TIME COMPLEXITY: O(log10(N))  -> Number of digits in integer x.
  SPACE COMPLEXITY: O(1)         -> Uses only a few variables.
  =============================================================================
*/

```