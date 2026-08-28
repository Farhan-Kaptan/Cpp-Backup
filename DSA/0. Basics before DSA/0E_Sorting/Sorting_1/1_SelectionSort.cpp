// Finds the smallest element in the unsorted section of the array and swaps it into its correct position at the front, 
// repeating this step until everything is ordered.
#include <iostream>
#include <vector>
#include <utility>

using namespace std;

int main() 
{
    int n;
    cout << "Enter size of array: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter elements: ";
    for (int i = 0; i < n; i++) 
    {
        cin >> arr[i];
    }

    // Selection Sort Algorithm
    for (int i = 0; i < n - 1; i++) 
    {
        int minIndex = i; // Assume current index holds the minimum element

        // Search for the smallest element in the unsorted portion [i+1 ... n-1]
        for (int j = i + 1; j < n; j++) 
        {
            if (arr[j] < arr[minIndex]) 
            {
                minIndex = j; // Update index of minimum element
            }
        }

        // Swap the smallest element with the current starting index
        if (minIndex != i) 
        {
            swap(arr[i], arr[minIndex]);
        }
    }

    // Output sorted array
    cout << "Sorted array: ";
    for (int num : arr) 
    {
        cout << num << " ";
    }
    cout << "\n";

    return 0;
}

/* 
  =============================================================================
  SELECTION SORT: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. TIME COMPLEXITY:
     - Best Case    : O(N^2)
     - Average Case : O(N^2)
     - Worst Case   : O(N^2)
     (Always runs two nested loops, making N*(N - 1) / 2 total comparisons).

  2. SPACE COMPLEXITY:
     - Auxiliary Space: O(1) [In-Place algorithm, no extra memory used].

  3. KEY RULES TO REMEMBER:
     - Outer Loop : Iterates `i` from `0` to `n - 2`.
     - Inner Loop : Iterates `j` from `i + 1` to `n - 1`.
     - Comparison : Always check `arr[j] < arr[minIndex]`, never compare adjacent elements.
     - Stability  : Unstable (swapping can change the relative order of duplicate elements).
  =============================================================================
*/