// A divide-and-conquer algorithm that recursively splits the array into two halves until single elements remain, 
// then merges the sorted halves back together in order.

//Divide and Merge ---> Merge Sort
#include <iostream>
#include <vector>

using namespace std;

void Merge(vector<int> &vec, int low, int mid, int high)
{
    vector<int> temp_arr;
    int left = low;
    int right = mid + 1;

    // Merge two sorted halves into temp_arr
    while (left <= mid && right <= high)
    {
        // Use <= to maintain stability (preserve relative order of duplicates)
        if (vec[left] <= vec[right])
        {
            temp_arr.emplace_back(vec[left]);
            left++;
        }
        else
        {
            temp_arr.emplace_back(vec[right]);
            right++;
        }
    }

    // Copy remaining elements from left half
    while (left <= mid)
    {
        temp_arr.emplace_back(vec[left]);
        left++;
    }

    // Copy remaining elements from right half
    while (right <= high)
    {
        temp_arr.emplace_back(vec[right]);
        right++;
    }

    // Copy merged elements back into original array
    for (int i = low; i <= high; i++)
    {
        vec[i] = temp_arr[i - low];
    }
}

void MergeSort(vector<int> &vec, int low, int high)
{
    // Base Case: Subarray has 1 or 0 elements
    if (low >= high)
        return;

    int mid = low + (high - low) / 2; // Prevents potential integer overflow

    MergeSort(vec, low, mid);       // Sort left half
    MergeSort(vec, mid + 1, high);   // Sort right half
    Merge(vec, low, mid, high);     // Merge sorted halves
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
        MergeSort(vec, 0, vec.size() - 1);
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
  MERGE SORT: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. TIME COMPLEXITY:
     - Best Case    : O(N log N)
     - Average Case : O(N log N)
     - Worst Case   : O(N log N)
     (Array is divided into log N levels, and each level performs total O(N) merge work).

  2. SPACE COMPLEXITY:
     - Auxiliary Space: O(N) [Extra space required for temp_arr during merge step]
     - Call Stack Space: O(log N) recursion depth

  3. KEY RULES TO REMEMBER:
     - Base Case    : `if (low >= high) return;` prevents invalid bounds access.
     - Mid Calculation : `mid = low + (high - low) / 2` avoids integer overflow.
     - Stability    : Stable when using `vec[left] <= vec[right]` condition during merge.
     - Out-of-Place  : Requires extra memory allocation for the temporary array.
  =============================================================================
*/