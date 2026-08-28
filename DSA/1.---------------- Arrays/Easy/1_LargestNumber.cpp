// Finds the largest element in an array using Brute Force (Sorting) and Optimal (Linear Iteration) methods.
#include <iostream>
#include <vector>
#include <algorithm> // Explicitly included for std::sort

using namespace std;

// Brute Force Approach: Sort the array and return the last element
// Time Complexity: O(N log N) | Space Complexity: O(1) or O(N) depending on sort implementation
int LargestElement_BruteForce(vector<int> arr) // Passed by value to avoid modifying original vector
{
    sort(arr.begin(), arr.end());
    return arr.back();
}

// Optimal Approach: Single linear pass tracking the maximum value
// Time Complexity: O(N) | Space Complexity: O(1)
int LargestElement_Optimal(const vector<int> &arr)
{
    int max_val = arr[0];
    for (size_t i = 1; i < arr.size(); i++)
    {
        if (arr[i] > max_val)
        {
            max_val = arr[i];
        }
    }
    return max_val;
}

int main()
{
    int len;
    cout << "Enter the length of Array : ";
    cin >> len;

    if (len <= 0)
    {
        cout << "Invalid array size.\n";
        return 0;
    }

    vector<int> arr(len);
    cout << "Enter the elements of Array : ";
    for (int i = 0; i < len; i++)
    {
        cin >> arr[i];
    }

    cout << "Largest element (Brute Force) : " << LargestElement_BruteForce(arr) << "\n";
    cout << "Largest element (Optimal)     : " << LargestElement_Optimal(arr) << "\n";

    return 0;
}

/* 
  =============================================================================
  LARGEST ELEMENT IN AN ARRAY: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. BRUTE FORCE APPROACH (Sorting):
     - Idea            : Sort the array in ascending order and return `arr[n - 1]`.
     - Time Complexity : O(N log N) [Due to sorting]
     - Space Complexity: O(1) auxiliary space (or O(N) if working on a copy).

  2. OPTIMAL APPROACH (Linear Scan):
     - Idea            : Maintain a `max_val` variable initialized to `arr[0]` and iterate through the array once.
     - Time Complexity : O(N) [Single loop traversal]
     - Space Complexity: O(1) [In-place execution, no extra memory used].

  3. KEY RULES TO REMEMBER:
     - Base Case / Edge Case : Always check if the array is empty before accessing `arr[0]`.
     - Standard C++ Practice : Avoid VLAs (`int arr[len]`); preference should be given to `std::vector<int>`.
  =============================================================================
*/