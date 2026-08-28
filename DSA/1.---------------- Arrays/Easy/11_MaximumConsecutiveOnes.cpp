// Finds the maximum number of consecutive 1s in a binary array.
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 1. USER STYLE APPROACH: Track counter and update max_ones on 0 or loop exit
// Time Complexity: O(N) | Space Complexity: O(1)
int MaxConsecutiveOnes_UserStyle(vector<int> &nums)
{
    int max_ones = 0;
    int counter = 0;

    for (int i : nums)
    {
        if (i == 0)
        {
            if (max_ones < counter)
                max_ones = counter;
            counter = 0;
            continue;
        }
        counter++;
    }

    if (max_ones < counter)
    {
        max_ones = counter;
    }

    return max_ones;
}

// 2. STANDARD OPTIMAL APPROACH: Increment on 1 and update max dynamically
// Time Complexity: O(N) | Space Complexity: O(1)
int MaxConsecutiveOnes_Standard(vector<int> &nums)
{
    int max_ones = 0;
    int counter = 0;

    for (int num : nums)
    {
        if (num == 1)
        {
            counter++;
            max_ones = max(max_ones, counter);
        }
        else
        {
            counter = 0;
        }
    }

    return max_ones;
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

    cout << "Array : [";
    for (int i = 0; i < len; i++)
    {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n";

    int result = MaxConsecutiveOnes_UserStyle(vec);
    cout << "Maximum consecutive 1s in the Array : " << result << "\n";

    return 0;
}

/* 
  =============================================================================
  MAX CONSECUTIVE ONES: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. USER STYLE APPROACH:
     - Idea            : Iterate through array. When encountering `0`, compare `counter` with `max_ones` and reset `counter = 0`. Increment `counter` when `1` is seen.
     - Time Complexity : O(N) [Single linear scan]
     - Space Complexity: O(1) [In-place tracking variables]

  2. STANDARD OPTIMAL APPROACH:
     - Idea            : Increment `counter` on `1` and update `max_ones = max(max_ones, counter)` dynamically on every step. Reset `counter = 0` when `0` occurs.
     - Time Complexity : O(N)
     - Space Complexity: O(1)

  3. KEY LESSONS & EDGE CASES:
     - Trailing Ones   : Always compare `max_ones` and `counter` one final time after loop termination to handle arrays ending with `1`s (e.g., `[1, 1, 1]`).
     - Real-Time Max   : Updating `max_ones = max(max_ones, counter)` inside the `num == 1` block eliminates the need for trailing checks after the loop.
  =============================================================================
*/