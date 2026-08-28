// Builds the sorted array one item at a time by picking an unsorted element and shifting/swapping it into its correct relative spot among the already-sorted elements on its left.
#include <iostream>
#include <vector>
#include <utility> // Explicitly included for std::swap

using namespace std;

void InsertionSort(vector<int> &vec)
{
    int len = vec.size();
    for (int i = 1; i < len; i++)
    {
        int j = i;
        // Move element leftward into sorted sub-array until it reaches its correct position
        while (j > 0 && vec[j - 1] > vec[j])
        {
            swap(vec[j], vec[j - 1]);
            j--;
        }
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

    InsertionSort(vec);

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
  INSERTION SORT: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. TIME COMPLEXITY:
     - Best Case    : O(N) [When array is already sorted, while loop condition fails instantly]
     - Average Case : O(N^2)
     - Worst Case   : O(N^2) [When array is reverse sorted]

  2. SPACE COMPLEXITY:
     - Auxiliary Space: O(1) [In-Place algorithm, no extra memory used].

  3. KEY RULES TO REMEMBER:
     - Outer Loop : Starts `i` from `1` to `len - 1` (assumes index 0 is initially sorted).
     - Inner Loop : `while (j > 0 && vec[j - 1] > vec[j])` pushes the element leftward.
     - Early Exit : If `vec[j - 1] <= vec[j]`, the element is already in place and loop terminates.
     - Stability  : Stable (equal elements retain their original relative order).
  =============================================================================
*/