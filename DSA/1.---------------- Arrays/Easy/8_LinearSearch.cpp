// Searches for a target element in an unsorted array using Linear Search.
#include <iostream>
#include <vector>

using namespace std;

// OPTIMAL APPROACH (Your Style & Standard): Single-Pass Sequential Search
// Time Complexity: O(N) | Space Complexity: O(1)
int LinearSearch_UserStyle(const vector<int> &vec, int target)
{
    for (size_t i = 0; i < vec.size(); i++)
    {
        if (vec[i] == target)
        {
            return i; // Target found, return index
        }
    }
    return -1; // Target not present in array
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

    int num;
    cout << "Enter the element you want to find : ";
    cin >> num;

    cout << "Array : [";
    for (int i = 0; i < len; i++)
    {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n";

    int result_index = LinearSearch_UserStyle(vec, num);

    if (result_index != -1)
    {
        cout << num << " is at index " << result_index << ".\n";
    }
    else
    {
        cout << num << " was not found in the array.\n";
    }

    return 0;
}

/* 
  =============================================================================
  LINEAR SEARCH IN AN UNSORTED ARRAY: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. OPTIMAL APPROACH (Linear Scan):
     - Idea            : Sequentially iterate from index 0 to N-1 and compare each element with target `k`.
     - Time Complexity : Best Case  : O(1) [Element found at index 0]
                         Worst Case : O(N) [Element at last index or missing]
     - Space Complexity: O(1) [In-place check, zero extra space]

  2. KEY RULES TO REMEMBER:
     - Unsorted Arrays : Linear search is the only option when elements aren't sorted.
     - Return Value    : Return early as soon as the target is found to avoid redundant iterations.
  =============================================================================
*/