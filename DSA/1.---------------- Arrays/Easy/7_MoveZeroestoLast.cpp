// Moves all zeroes to the end of an array while maintaining the relative order 
// of non-zero elements using Brute Force, Better, and two Optimal approaches.
#include <iostream>
#include <vector>
#include <utility> // For std::swap

using namespace std;

// 1. BRUTE FORCE APPROACH: Using a temporary vector to collect non-zero elements
// Time Complexity: O(N) | Space Complexity: O(N)
void MoveZeroes_BruteForce(vector<int> &nums)
{
    int n = nums.size();
    if (n <= 1) return;

    vector<int> temp;

    for (int num : nums)
    {
        if (num != 0)
            temp.push_back(num);
    }

    for (size_t i = 0; i < temp.size(); i++)
    {
        nums[i] = temp[i];
    }

    for (size_t i = temp.size(); i < n; i++)
    {
        nums[i] = 0;
    }
}

// 2. BETTER APPROACH: Two-Pass Shift & Fill (In-Place)
// Time Complexity: O(N) | Space Complexity: O(1)
void MoveZeroes_Better(vector<int> &nums)
{
    int n = nums.size();
    if (n <= 1) return;

    int last_non_zero_index = 0;

    for (int i = 0; i < n; i++)
    {
        if (nums[i] != 0)
        {
            nums[last_non_zero_index++] = nums[i];
        }
    }

    while (last_non_zero_index < n)
    {
        nums[last_non_zero_index++] = 0;
    }
}

// 3A. OPTIMAL APPROACH 1 (Your LeetCode Approach): Search First Zero + Advance
// Finds the first zero explicitly, then advances 'i' whenever a swap occurs.
// Time Complexity: O(N) | Space Complexity: O(1)
void MoveZeroes_Optimal_UserStyle(vector<int> &nums)
{
    int len = nums.size();
    if (len <= 1) return;

    // Find the first zero element position
    int i = 0;
    while (i < len && nums[i] != 0)
    {
        i++;
    }

    // Swap non-zero elements into position i
    int j = i + 1;
    while (j < len)
    {
        if (nums[j] != 0)
        {
            swap(nums[i], nums[j]);
            // Advance i to the next zero
            while (i < len && nums[i] != 0)
            {
                i++;
            }
        }
        j++;
    }
}

// 3B. OPTIMAL APPROACH 2 (Standard Two-Pointer): Single Pass Swap
// Finds first zero using a loop, then swaps and increments 'i' directly.
// Time Complexity: O(N) | Space Complexity: O(1)
void MoveZeroes_Optimal_Standard(vector<int> &nums)
{
    int n = nums.size();
    if (n <= 1) return;

    int i = -1;
    for (int k = 0; k < n; k++)
    {
        if (nums[k] == 0)
        {
            i = k;
            break;
        }
    }

    if (i == -1) return; // No zeroes found

    for (int j = i + 1; j < n; j++)
    {
        if (nums[j] != 0)
        {
            swap(nums[i], nums[j]);
            i++;
        }
    }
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

    // You can test either optimal function here:
    MoveZeroes_Optimal_UserStyle(vec);

    cout << "Array after moving zeroes : ";
    for (int num : vec)
    {
        cout << num << " ";
    }
    cout << "\n";

    return 0;
}

/* 
  =============================================================================
  MOVE ZEROES TO END: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. BRUTE FORCE (Temporary Vector):
     - Idea            : Store non-zeroes in `temp`, copy back to `nums`, pad rest with `0`.
     - Time Complexity : O(N)
     - Space Complexity: O(N) auxiliary space.

  2. BETTER (Shift & Fill - Two Pass):
     - Idea            : Overwrite front with non-zero values, fill remaining array indices with `0`.
     - Time Complexity : O(N)
     - Space Complexity: O(1)

  3. OPTIMAL APPROACHES (In-Place Swapping):
     - User Style      : Finds the first zero with pointer `i`. When `j` encounters a non-zero, swaps with `i` and scans `i` forward to the next zero.
     - Standard Style  : Finds first zero `i`. Loops `j` from `i+1` to `N-1`. Swaps when `nums[j] != 0` and increments `i++`.
     - Time Complexity : O(N) for both.
     - Space Complexity: O(1) for both.
  =============================================================================
*/