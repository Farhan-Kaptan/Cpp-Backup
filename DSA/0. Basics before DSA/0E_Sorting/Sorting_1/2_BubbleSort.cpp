// Repeatedly compares adjacent elements side-by-side and swaps them if they are in the wrong order,
// causing the largest unsorted values to "bubble up" to the end of the array on each pass.
#include <iostream>
#include <vector>
#include <utility> // Explicitly included for std::swap

using namespace std;

void BubbleSort(vector<int> &vec)
{
    int len = vec.size();
    for (int i = 0; i < len - 1; i++)
    {
        bool swapped = false; // Tracks if any swap happens in this pass

        for (int j = 0; j < len - i - 1; j++)
        {
            if (vec[j] > vec[j + 1])
            {
                swap(vec[j], vec[j + 1]);
                swapped = true; // Mark swap executed
            }
        }

        // If no elements were swapped, array is already sorted
        if (!swapped)
            break;
    }
}

int main()
{
    vector<int> vec;
    int len, temp_num;

    cout << "Enter size of array : ";
    cin >> len;

    cout << "Enter the elements of array : ";
    for (int i = 0; i < len; i++)
    {
        cin >> temp_num;
        vec.emplace_back(temp_num);
    }

    BubbleSort(vec);

    cout << "Sorted Array : ";
    for (int i = 0; i < len; i++)
    {
        cout << vec[i] << "  ";
    }
    cout << "\n";

    return 0;
}

/* 
  =============================================================================
  BUBBLE SORT: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. TIME COMPLEXITY:
     - Best Case    : O(N) [When array is already sorted, breaks early via flag]
     - Average Case : O(N^2)
     - Worst Case   : O(N^2) [When array is reverse sorted]

  2. SPACE COMPLEXITY:
     - Auxiliary Space: O(1) [In-Place algorithm, no extra memory used].

  3. KEY RULES TO REMEMBER:
     - Outer Loop : Iterates `i` from `0` to `len - 2` (tracks total passes).
     - Inner Loop : Iterates `j` from `0` to `len - i - 2` (compares adjacent pairs).
     - Early Exit : Adding a `swapped` boolean flag reduces best-case time from O(N^2) to O(N).
     - Stability  : Stable (does not swap duplicate values of equal size).
  =============================================================================
*/