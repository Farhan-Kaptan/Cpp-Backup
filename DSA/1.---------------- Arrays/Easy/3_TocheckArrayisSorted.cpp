// Checks if an array is sorted in non-decreasing order using Brute Force, Better, and Optimal approaches.
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 1. BRUTE FORCE APPROACH: Create a sorted copy of the array and compare element-by-element
// Time Complexity: O(N log N) | Space Complexity: O(N)
bool Array_Checker_Brute(const vector<int> &arr)
{
    vector<int> temp = arr;
    sort(temp.begin(), temp.end());
    for (size_t i = 0; i < arr.size(); i++)
    {
        if (arr[i] != temp[i]) return false;
    }
    return true;
}

// 2. BETTER APPROACH: Check adjacent elements pairwise using nested loops (Checking all pairs)
// Time Complexity: O(N^2) | Space Complexity: O(1)
bool Array_Checker_Better(const vector<int> &arr)
{
    int n = arr.size();
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (arr[i] > arr[j]) return false;
        }
    }
    return true;
}

// 3. OPTIMAL APPROACH: Single-pass linear scan comparing adjacent elements
// Time Complexity: O(N) | Space Complexity: O(1)
bool Array_Checker_Optimal(const vector<int> &arr)
{
    if (arr.size() <= 1) return true;

    for (size_t i = 1; i < arr.size(); i++)
    {
        if (arr[i - 1] > arr[i]) return false;
    }
    return true;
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

   if (Array_Checker_Optimal(vec))
       cout << "The array is sorted.\n";
   else
       cout << "The array is not sorted.\n";

   return 0;
}

/* 
  =============================================================================
  CHECK IF AN ARRAY IS SORTED: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. BRUTE FORCE APPROACH (Sorting Copy):
     - Idea            : Copy array, sort the copy via `std::sort`, and compare elements.
     - Time Complexity : O(N log N)
     - Space Complexity: O(N) [Extra space for copied vector].

  2. BETTER APPROACH (Pairwise Comparison):
     - Idea            : Check every pair $(i, j)$ where $i < j$ to see if `arr[i] > arr[j]`.
     - Time Complexity : O(N^2)
     - Space Complexity: O(1)

  3. OPTIMAL APPROACH (Linear Scan):
     - Idea            : Traverse array once. If any element is smaller than its preceding element (`arr[i-1] > arr[i]`), it's unsorted.
     - Time Complexity : O(N)
     - Space Complexity: O(1) [In-place check].

  4. KEY RULES TO REMEMBER:
     - Edge Cases      : Arrays of size 0 or 1 are inherently sorted (`return true`).
     - Non-Decreasing  : Handles duplicate elements safely (e.g., `[1, 2, 2, 3]` is considered sorted).
  =============================================================================
*/