// Solves Binary Search on a Sorted Array using Iterative O(log N) and Recursive O(log N) approaches.
#include <iostream>
#include <vector>

using namespace std;

// 1. USER APPROACH (Variety 1): Iterative Binary Search
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int BinarySearch_Iterative(vector<int> &nums, int target)
{
    int low = 0, high = nums.size() - 1;
    while (low <= high)
    {
        int mid = (low + high) / 2;
        if (nums[mid] == target)
            return mid;
        else if (nums[mid] < target)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

// 2. USER APPROACH (Variety 2): Recursive Binary Search Helper
// Time Complexity: O(log N) | Space Complexity: O(log N) auxiliary recursion stack space
int bs(vector<int> &nums, int low, int high, int target)
{
    if (low > high)
        return -1;
    int mid = (low + high) / 2;
    if (nums[mid] == target)
        return mid;
    else if (nums[mid] > target)
        return bs(nums, low, mid - 1, target);
    return bs(nums, mid + 1, high, target);
}

// Driver wrapper for Recursive Binary Search
int BinarySearch_Recursive(vector<int> &nums, int target)
{
    return bs(nums, 0, nums.size() - 1, target);
}

// 3. STANDARD OPTIMAL ALTERNATIVE: Iterative with Overflow-Safe Mid Calculation
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
int BinarySearch_StandardOptimal(const vector<int> &nums, int target)
{
    int low = 0, high = (int)nums.size() - 1;

    while (low <= high)
    {
        // Prevents integer overflow when (low + high) exceeds INT_MAX
        int mid = low + (high - low) / 2;

        if (nums[mid] == target)
            return mid;
        else if (nums[mid] < target)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

int main()
{
    vector<int> vec;
    int len, target;

    cout << "Enter the length of Array : ";
    cin >> len;

    if (len <= 0)
    {
        cout << "Invalid Array Size.\n";
        return 0;
    }

    cout << "Enter the elements of Sorted Array : ";
    for (int i = 0; i < len; i++)
    {
        int temp_var;
        cin >> temp_var;
        vec.push_back(temp_var);
    }

    cout << "Enter target value to search : ";
    cin >> target;

    cout << "\nArray : [";
    for (int i = 0; i < len; i++)
    {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n\n";

    int index_iter = BinarySearch_Iterative(vec, target);
    int index_rec = BinarySearch_Recursive(vec, target);

    cout << "Target index (Iterative) : " << index_iter << "\n";
    cout << "Target index (Recursive) : " << index_rec << "\n";

    return 0;
}

/* 
  =============================================================================
  BINARY SEARCH (FIND K IN SORTED ARRAY): COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PREREQUISITE:
     - The input array must be monotonic (sorted in ascending or descending order).

  2. APPROACH COMPARISONS:
     - Iterative  : O(log N) time, O(1) auxiliary space. Preferred in production because it avoids call-stack overhead.
     - Recursive  : O(log N) time, O(log N) auxiliary space consumed by the function call stack.

  3. OVERFLOW PITFALL IN MID CALCULATION:
     - Formula: `mid = (low + high) / 2`[cite: 11]
       If `low` and `high` are both large positive integers near 2^31 - 1, their sum overflows into negative values.
     - Safe Formula: `mid = low + (high - low) / 2`
       Mathematically identical, but strictly eliminates arithmetic overflow.

  4. SEARCH SPACE REDUCTION:
     - `nums[mid] < target` -> target lies in right half -> discard left half: `low = mid + 1`[cite: 11].
     - `nums[mid] > target` -> target lies in left half -> discard right half: `high = mid - 1`[cite: 11].
  =============================================================================
*/