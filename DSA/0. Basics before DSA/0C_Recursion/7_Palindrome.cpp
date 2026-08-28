#include <iostream>
#include <string>
#include <cctype> // Included explicitly for std::isalnum and std::tolower best practices

using namespace std;

// Helper function to clean non-alphanumeric characters and convert to lowercase
string removeNonAlphanumeric(const string &s)                     
{
    string modifiedString = "";
    for (char ch : s)
    {
        if (isalnum(ch))                                    
            modifiedString += tolower(ch);                      
    }
    return modifiedString;
}

// ============================================================================
// APPROACH 1: Iterative Two-Pointer (Extra String)
// Time Complexity: O(N) | Space Complexity: O(N) extra string
// ============================================================================
bool PalindromeCheckerNormal(string s)
{
    string st = removeNonAlphanumeric(s);
    
    int left = 0;
    int right = (int)st.size() - 1;

    // Use left < right to safely handle empty or 1-char strings
    while (left < right)
    {
        if (st[left] != st[right]) 
            return false;
            
        left++;
        right--;
    }
    return true;
}

// ============================================================================
// APPROACH 2: Recursive Palindrome (Extra String)
// Time Complexity: O(N) | Space Complexity: O(N) stack frames + O(N) extra string
// ============================================================================
bool isPalindromeRecursiveHelper(const string &m, int i)
{
    // Base Case 1: Reached or passed middle element -> valid palindrome
    if (i >= m.size() / 2) 
        return true;

    // Base Case 2: Mismatch found -> not a palindrome
    if (m[i] != m[m.size() - i - 1]) 
        return false;

    // Recursive Step: Check next inner pair
    return isPalindromeRecursiveHelper(m, i + 1);
}

bool PalindromeCheckerRecursive(string s)
{
    string cleaned = removeNonAlphanumeric(s);
    return isPalindromeRecursiveHelper(cleaned, 0);
}

// ============================================================================
// APPROACH 3: Two-Pointer In-Place (Optimal for LeetCode)
// Time Complexity: O(N) | Space Complexity: O(1) auxiliary space
// ============================================================================
bool isPalindromeOptimal(string s) 
{
    int left = 0;
    int right = (int)s.length() - 1;

    while (left < right) 
    {
        // Skip non-alphanumeric characters from left
        while (left < right && !isalnum(s[left])) {
            left++;
        }
        // Skip non-alphanumeric characters from right
        while (left < right && !isalnum(s[right])) {
            right--;
        }

        // Compare after converting both to lowercase
        if (tolower(s[left]) != tolower(s[right])) {
            return false;
        }

        left++;
        right--;
    }
    return true;
}

int main() 
{
    string s;
    cout << "Enter a string : ";
    getline(cin, s);
    
    cout << "\n------------------------------------------------\n";
    
    if (PalindromeCheckerNormal(s))
        cout << "1. Iterative (Extra String) : The string is a Palindrome.\n";
    else
        cout << "1. Iterative (Extra String) : The string is NOT a Palindrome.\n";

    if (PalindromeCheckerRecursive(s))
        cout << "2. Recursive (Extra String) : The string is a Palindrome.\n";
    else
        cout << "2. Recursive (Extra String) : The string is NOT a Palindrome.\n";

    if (isPalindromeOptimal(s))
        cout << "3. Optimal In-Place         : The string is a Palindrome.\n";
    else
        cout << "3. Optimal In-Place         : The string is NOT a Palindrome.\n";

    cout << "------------------------------------------------\n";

    return 0;
}

/* 
  =============================================================================
  REVISION NOTES: Valid Palindrome (LeetCode 125)
  =============================================================================

  1. BOUNDARY & BASE CASE PLACEMENT:
     - Iterative: Use `while (left < right)` to gracefully handle empty `""` 
       or single-character `"a"` strings without index out-of-bound errors[cite: 9].
     - Recursive: Always evaluate base case `i >= size / 2` FIRST before 
       indexing `m[i]` or `m[size - i - 1]`.

  2. RECURSION PROPAGATION:
     - Always use `return` on the recursive call: `return helper(m, i + 1);`
     - Clean/filter the string ONCE before launching the recursion stack 
       to preserve $O(N)$ runtime.

  3. COMPLEXITY MATRIX:
     - Approach 1 (Iterative + New String): Time $O(N)$, Space $O(N)$[cite: 9]
     - Approach 2 (Recursive + New String): Time $O(N)$, Space $O(N)$ call stack + $O(N)$ string
     - Approach 3 (In-Place Two-Pointer)  : Time $O(N)$, Space $O(1)$ auxiliary space[cite: 9]
  =============================================================================
*/