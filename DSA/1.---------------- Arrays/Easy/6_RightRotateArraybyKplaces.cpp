// Rotates an array to the right by K steps using Brute Force, Better, and Optimal approaches.
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 1. BRUTE FORCE APPROACH: Shift elements right by 1 position, repeated K times
// Time Complexity: O(N * K) | Space Complexity: O(1)
void Rotate_Brute(vector<int> &nums, int k) 
{ 
    if (nums.empty()) return;
    int len = nums.size();
    k = k % len; // Handle cases where k > len

    for (int i = 0; i < k; i++)
    {
        int last_element = nums[len - 1];
        for (int j = len - 2; j >= 0; j--)
        {
            nums[j + 1] = nums[j];
        }
        nums[0] = last_element;
    }
}

// 2. BETTER APPROACH: Store last K elements in a temporary vector, shift rest right, copy temp back
// Time Complexity: O(N) | Space Complexity: O(K)
void Rotate_Better(vector<int> &nums, int k) 
{ 
    if (nums.empty()) return;
    int len = nums.size();
    k = k % len;                  
    if (k == 0) return;

    vector<int> temp(k);
    
    // Copy last K elements into temp
    for (int i = 0; i < k; i++)
    {
        temp[i] = nums[len - k + i];
    }
    
    // Shift the first (len - k) elements to the right by K positions
    for (int i = len - k - 1; i >= 0; i--)
    {
        nums[i + k] = nums[i];
    }
    
    // Copy elements from temp back to the beginning
    for (int i = 0; i < k; i++)
    {
        nums[i] = temp[i];
    }
}

// 3. OPTIMAL APPROACH: 3-Step Array Reversal Algorithm
// Step 1: Reverse first (N - K) elements
// Step 2: Reverse last K elements
// Step 3: Reverse the entire array
// Time Complexity: O(N) | Space Complexity: O(1)
void Rotate_Optimal(vector<int> &nums, int k) 
{ 
    if (nums.empty()) return;
    int len = nums.size();
    k = k % len;
    if (k == 0) return;

    reverse(nums.begin(), nums.end() - k);
    reverse(nums.end() - k, nums.end());
    reverse(nums.begin(), nums.end());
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

    int pass;
    cout << "How many Right Rotations you have to perform : ";
    cin >> pass;

    cout << "Array before Rotation : [";
    for (int i = 0; i < len; i++)
    {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n";
   
    Rotate_Optimal(vec, pass);

    cout << "Rotated Array         : [";
    for (int i = 0; i < len; i++)
    {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n";

    return 0;
}

/* 
  =============================================================================
  ROTATE ARRAY RIGHT BY K STEPS: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. BRUTE FORCE APPROACH (Shift by 1 position K times):
     - Idea            : Shift every element right by 1 position and place `last_element` at index 0. Repeat `k` times.
     - Time Complexity : O(N * K) [In worst case K = N - 1, leading to O(N^2)]
     - Space Complexity: O(1)

  2. BETTER APPROACH (Temporary Vector Slicing):
     - Idea            : Store last `K` elements in `temp` vector. Shift `0` to `N - K - 1` right by `K`. Copy `temp` to index 0.
     - Time Complexity : O(N) [O(N - K) + O(K) + O(K)]
     - Space Complexity: O(K) [Auxiliary space for temp vector]

  3. OPTIMAL APPROACH (3-Step Reversal):
     - Idea            : 
                         1. `reverse(0, N - K - 1)`
                         2. `reverse(N - K, N - 1)`
                         3. `reverse(0, N - 1)`
     - Time Complexity : O(N) [O(N - K) + O(K) + O(N) = O(2N) = O(N)]
     - Space Complexity: O(1) [In-place array manipulation]

  4. KEY RULES TO REMEMBER:
     - Optimization    : Always compute `k = k % N`. Rotations repeat every `N` steps.
     - Left Rotation   : To rotate LEFT by K steps instead of RIGHT, change step order:
                         1. `reverse(0, K - 1)`
                         2. `reverse(K, N - 1)`
                         3. `reverse(0, N - 1)`
  =============================================================================
*/