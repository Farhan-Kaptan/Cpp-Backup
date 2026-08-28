// Picks a 'pivot' element and partitions the array such that all smaller elements are on its left and larger elements on its right, then recursively sorts the sub-arrays.
#include <iostream>
#include <vector>
#include <utility> // Explicitly included for std::swap

using namespace std;

int QuickSortHelper(vector<int> &vec, int low, int high)
{
    int pivot = vec[low];
    int i = low;
    int j = high;

    while (i < j)
    {
        // Find first element greater than pivot from left
        while (vec[i] <= pivot && i < high)
        {
            i++;
        }
        // Find first element smaller than or equal to pivot from right
        while (vec[j] > pivot && j > low)
        {
            j--;
        }
        // Swap out-of-order elements
        if (i < j) 
            swap(vec[i], vec[j]);
    }

    // Unconditionally place pivot at its correct sorted position (index j)
    swap(vec[low], vec[j]);
    return j;
}

void QuickSort(vector<int> &vec, int low, int high)
{
    // Base Case: Subarray has 1 or 0 elements
    if (low >= high)
        return;

    int partition_index = QuickSortHelper(vec, low, high);
    
    QuickSort(vec, low, partition_index - 1);  // Sort left sub-array
    QuickSort(vec, partition_index + 1, high); // Sort right sub-array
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

    if (!vec.empty())
    {
        QuickSort(vec, 0, vec.size() - 1);
    }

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
  QUICK SORT: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. TIME COMPLEXITY:
     - Best Case    : O(N log N) [When pivot splits array into equal halves]
     - Average Case : O(N log N)
     - Worst Case   : O(N^2)     [When array is already sorted or reverse sorted and extreme element is picked as pivot]

  2. SPACE COMPLEXITY:
     - Auxiliary Space: O(1) [In-Place algorithm, sorts without extra temporary array]
     - Call Stack Space: O(log N) average, O(N) worst-case recursion stack

  3. KEY RULES TO REMEMBER:
     - Partition    : `QuickSortHelper` places pivot at index `j` where left side <= pivot and right side > pivot.
     - Pointer `i`  : Moves forward searching for `vec[i] > pivot` while `i < high`.
     - Pointer `j`  : Moves backward searching for `vec[j] <= pivot` while `j > low`.
     - Stability    : Unstable (swapping elements across long distances changes relative order of duplicates).
  =============================================================================
*/