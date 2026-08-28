#include <iostream>
#include <utility> // For std::swap

using namespace std;

// ============================================================================
// APPROACH 1: Two-Pointer Recursion (Your Approach)
// Time Complexity: O(N) | Space Complexity: O(N/2) call stack
// ============================================================================
void ReverseTwoPointer(int arr[], int n, int i = 0)
{
    // Base Case: Stop when pointers meet or cross
    if (i >= n) return;

    // Swap elements at left and right indices
    swap(arr[i], arr[n]);

    // Move left pointer forward (i+1) and right pointer backward (n-1)
    ReverseTwoPointer(arr, n - 1, i + 1);
}

// ============================================================================
// APPROACH 2: Single-Pointer Recursion
// Time Complexity: O(N) | Space Complexity: O(N/2) call stack
// ============================================================================
void ReverseSinglePointer(int arr[], int size, int i = 0)
{
    // Base Case: Stop once we reach the midpoint of the array
    if (i >= size / 2) return;

    // Swap arr[i] with its corresponding element from the end
    swap(arr[i], arr[size - 1 - i]);

    // Recurse for next index
    ReverseSinglePointer(arr, size, i + 1);
}

// ============================================================================
// APPROACH 3: Iterative Two-Pointer (Best for Production)
// Time Complexity: O(N) | Space Complexity: O(1) auxiliary space
// ============================================================================
void ReverseIterative(int arr[], int size)
{
    int left = 0;
    int right = size - 1;

    while (left < right)
    {
        swap(arr[left], arr[right]);
        left++;
        right--;
    }
}

// Helper function to print array
void printArray(const int arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}

int main()
{
    int arr1[] = {1, 2, 3, 4, 5};
    int n1 = sizeof(arr1) / sizeof(arr1[0]);

    cout << "Original Array: ";
    printArray(arr1, n1);

    cout << "\n----------------------------------------\n";
    
    // 1. Two-Pointer Recursive
    ReverseTwoPointer(arr1, n1 - 1);
    cout << "Reversed (Two-Pointer Recursive)  : ";
    printArray(arr1, n1);

    // 2. Single-Pointer Recursive (reversing back to original)
    ReverseSinglePointer(arr1, n1);
    cout << "Reversed Back (Single-Pointer)    : ";
    printArray(arr1, n1);

    // 3. Iterative Approach
    ReverseIterative(arr1, n1);
    cout << "Reversed (Iterative Approach)     : ";
    printArray(arr1, n1);

    cout << "----------------------------------------\n";

    return 0;
}

/* 
  =============================================================================
  REVISION NOTES: Array Reversal Techniques
  =============================================================================

  1. TWO-POINTER APPROACH:
     - Maintains start (`left`) and end (`right`) pointers[cite: 9].
     - Swaps `arr[left]` and `arr[right]`, then increments `left` and 
       decrements `right` until `left >= right`[cite: 9].

  2. SINGLE-POINTER TRICK:
     - The element symmetric to index `i` in an array of size `N` is `N - 1 - i`.
     - Only loop/recurse up to `N / 2` times.

  3. TIME & SPACE COMPLEXITY:
     - Recursive Approaches: Time O(N), Space O(N) due to recursion stack.
     - Iterative Approach:   Time O(N), Space O(1) in-place reversal.
  =============================================================================
*/