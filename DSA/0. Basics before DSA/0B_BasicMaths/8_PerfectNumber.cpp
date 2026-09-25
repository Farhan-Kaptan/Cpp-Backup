// Solves Perfect Number (sum of proper divisors equals num) using Brute Force O(N) and Optimal Square Root Decomposition O(sqrt(N)).
#include <iostream>
#include <cmath>

using namespace std;

// 1. USER ATTEMPT: Linear Scan of Proper Divisors
// Time Complexity: O(N) | Space Complexity: O(1) auxiliary space
bool checkPerfectNumber_BruteForce(int num) {
    int sum = 0;
    for(int i = 1; i <= num/2; i++)
    {
        if(num % i == 0) sum += i;
    }
    if(sum == num) return true;
    return false;
}

// 2. USER OPTIMAL APPROACH: Square Root Pair Decomposition
// Time Complexity: O(sqrt(N)) | Space Complexity: O(1) auxiliary space
bool checkPerfectNumber_Optimal_Sqrt(int num) {
    if(num == 1) return false;
    int sum = 1;
    int square_of_num = (int)sqrt(num);
    for(int i = 2; i <= square_of_num; i++)
    {
     if(num % i == 0) 
      if(i != num / i)
       sum += i + (num / i);
      else
       sum += i;
    }
    //if(num % square_of_num == 0) sum += sqrt(num);
    if(sum == num) return true;
    return false;
}

// 3. STANDARD CLEAN CONCISE VARIANT: Equivalent O(sqrt(N)) Loop without Explicit sqrt() Call
// Time Complexity: O(sqrt(N)) | Space Complexity: O(1) auxiliary space
bool checkPerfectNumber_StandardOptimal(int num) {
    if (num <= 1) return false;
    int sum = 1;

    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) {
            sum += i;
            if (i * i != num) {
                sum += num / i;
            }
        }
    }

    return sum == num;
}

int main() {
    int num;
    cout << "Enter a positive integer : ";
    cin >> num;

    if (num <= 0) {
        cout << "Invalid Input. Enter a positive integer.\n";
        return 0;
    }

    bool result = checkPerfectNumber_Optimal_Sqrt(num);

    if (result)
        cout << num << " is a Perfect Number.\n";
    else
        cout << num << " is NOT a Perfect Number.\n";

    return 0;
}

/* 
  =============================================================================
  PERFECT NUMBER: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM SUMMARY:
     - A perfect number is a positive integer that is equal to the sum of its positive
       divisors, excluding the number itself.
     - Example: 28 -> proper divisors are 1, 2, 4, 7, 14 -> 1 + 2 + 4 + 7 + 14 = 28.

  2. APPROACH COMPARISONS:
     - Brute Force  : O(N) time, O(1) space. Iterate from 1 up to N/2 and accumulate all divisors.
                      Causes TLE for large numbers (e.g., N = 10^8).
     - Sqrt Optimal : O(sqrt(N)) time, O(1) space. Divisors always appear in complementary pairs (i, num / i).
                      Iterating up to sqrt(N) captures both divisors in a single check.

  3. EDGE CASES:
     - num == 1: 1 has no proper divisors other than itself, so sum of proper divisors is 0 != 1. Always returns false.
     - Perfect Squares: When `i * i == num`, add `i` only once to avoid duplicate summation.
  =============================================================================
*/