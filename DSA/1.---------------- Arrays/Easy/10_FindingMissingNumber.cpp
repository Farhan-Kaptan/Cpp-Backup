// Finds the missing number from an array containing N distinct numbers in the range [0, N]
// using Brute Force, Better (Hashing), and two Optimal approaches (Sum Formula & XOR).
#include <iostream>
#include <vector>

using namespace std;

// 1. BRUTE FORCE APPROACH: Double loop checking existence of every number from 0 to N
// Time Complexity: O(N^2) | Space Complexity: O(1)
int MissingNumber_BruteForce(const vector<int> &nums)
{
    int len = nums.size();
    for (int i = 0; i <= len; i++)
    {
        bool found = false;
        for (int j = 0; j < len; j++)
        {
            if (nums[j] == i)
            {
                found = true;
                break;
            }
        }
        if (!found) return i;
    }
    return -1;
}

// 2. BETTER APPROACH: Frequency/Hash Array
// Time Complexity: O(N) | Space Complexity: O(N)
int MissingNumber_Better_Hash(const vector<int> &nums)
{
    int len = nums.size();
    vector<int> hash_arr(len + 1, 0); // Standard C++ dynamic vector instead of VLA

    for (int num : nums)
    {
        hash_arr[num]++;
    }

    for (int i = 0; i <= len; i++)
    {
        if (hash_arr[i] == 0) return i;
    }
    return -1;
}

// 3A. OPTIMAL APPROACH 1 (User Style - Sum Formula): Expected Sum - Actual Sum
// Time Complexity: O(N) | Space Complexity: O(1)
int MissingNumber_Optimal_Sum(const vector<int> &nums)
{
    long long n = nums.size();
    long long expected_sum = (n * (n + 1)) / 2; // Long long prevents integer overflow
    long long actual_sum = 0;

    for (int num : nums)
    {
        actual_sum += num;
    }

    return expected_sum - actual_sum;
}

// 3B. OPTIMAL APPROACH 2 (User Style & Standard - XOR Trick):
// Time Complexity: O(N) | Space Complexity: O(1)
int MissingNumber_Optimal_XOR(const vector<int> &nums)
{
    int len = nums.size();
    int xor1 = 0, xor2 = 0;

    for (int i = 0; i < len; i++)
    {
        xor1 ^= (i + 1); // XOR of numbers from 1 to N
        xor2 ^= nums[i]; // XOR of array elements
    }

    return xor1 ^ xor2;
}

int main()
{
    vector<int> vec;
    int len;

    cout << "Enter the length of Array : ";
    cin >> len;

    if (len <= 0)
    {
        cout << "Invalid Array Size.\n";
        return 0;
    }

    cout << "Enter the elements of Array : ";
    for (int i = 0; i < len; i++)
    {
        int temp_var;
        cin >> temp_var;
        vec.push_back(temp_var);
    }

    cout << "Array : [";
    for (int i = 0; i < len; i++)
    {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n";

    // Testing Optimal XOR approach
    int missing = MissingNumber_Optimal_XOR(vec);
    cout << missing << " is missing in the Array.\n";

    return 0;
}

/* 
  =============================================================================
  FIND MISSING NUMBER IN ARRAY: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. BRUTE FORCE (Linear Search 0 to N):
     - Idea            : For each number `i` from `0` to `N`, search through the entire array linearly[cite: 9].
     - Time Complexity : O(N^2)
     - Space Complexity: O(1)

  2. BETTER APPROACH (Hash Frequency Vector):
     - Idea            : Track element frequencies using a hash array of size `N + 1`[cite: 9]. The index with count `0` is missing[cite: 9].
     - Time Complexity : O(N)
     - Space Complexity: O(N) auxiliary space.

  3. OPTIMAL APPROACH 1 (Sum Formula):
     - Idea            : `Expected Sum - Actual Sum` where expected sum is `N * (N + 1) / 2`[cite: 9].
     - Time Complexity : O(N)
     - Space Complexity: O(1)
     - Pitfall         : `N * (N + 1)` can cause 32-bit integer overflow for large `N`. Use `long long`[cite: 9].

  4. OPTIMAL APPROACH 2 (XOR Bit Manipulation):
     - Idea            : `(1 ^ 2 ^ ... ^ N) ^ (nums[0] ^ nums[1] ^ ...)`[cite: 9]. Duplicate numbers evaluate to `0` (`A ^ A = 0`), leaving only the missing number[cite: 9].
     - Time Complexity : O(N)
     - Space Complexity: O(1)
     - Advantage       : Never encounters integer overflow compared to Sum formula[cite: 9].
  =============================================================================
*/