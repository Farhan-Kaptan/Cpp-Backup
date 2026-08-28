#include <iostream>

class Solution {
public:
    bool isPalindrome(int x) { 
        // Quick Edge Case: Negative numbers can never be palindromes (e.g., -121 -> 121-)
        if (x < 0) return false;

        long long num = x;   // Store original number to compare later
        long long rev = 0;   // FIXED: Initialize to 0 to avoid garbage memory values!

        while (x != 0) {
            int remainder = x % 10;
            rev = (rev * 10) + remainder;
            x /= 10;
        }

        // Return true (1) if reversed number matches original, otherwise false (0)
        return rev == num;
    }
};

/* 
  =============================================================================
  REVISION NOTES: LeetCode #9 - Palindrome Number
  =============================================================================
  
  KEY INTUITION:
  --------------
  A number is a palindrome if it reads the same backward as forward.
  We can reverse the digits using modulo (`% 10`) and integer division (`/ 10`),
  then check if the reversed number equals the original.

  EDGE CASES TO WATCH OUT FOR:
  ----------------------------
  1. Negative Numbers (e.g., -121):
     The minus sign makes it impossible to be a palindrome. Instantly return `false`.

  2. Numbers ending in 0 (except 0 itself):
     Numbers like 10, 100 cannot be palindromes because no integer starts with 0.

  3. Integer Overflow:
     Reversing a 32-bit integer might cause it to exceed `INT_MAX`. Using `long long`
     for `rev` prevents overflow crashes.

  COMPLEXITY:
  -----------
  - Time Complexity: O(log10(N)) -> We process each digit of x once.
  - Space Complexity: O(1)        -> Uses a constant amount of extra memory.
  =============================================================================
*/