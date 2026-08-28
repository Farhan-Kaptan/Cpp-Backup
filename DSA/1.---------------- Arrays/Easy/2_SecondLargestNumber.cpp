// Finds the second largest element in an array of non-negative integers (>= 0)
// using Brute Force, Better, and Optimal methods.
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 1. BRUTE FORCE APPROACH: Sort array & scan backward for distinct value
// Time Complexity: O(N log N) | Space Complexity: O(N)
int SecondLargest_Brute(vector<int> arr)
{
    int n = arr.size();
    if (n < 2) return -1;

    sort(arr.begin(), arr.end());
    int largest = arr[n - 1];

    for (int i = n - 2; i >= 0; i--)
    {
        if (arr[i] != largest)
            return arr[i];
    }
    return -1; // No distinct second largest found
}

// 2. BETTER APPROACH: Two-Pass Scan
// Pass 1: Find largest | Pass 2: Find largest value smaller than largest
// Time Complexity: O(2N) = O(N) | Space Complexity: O(1)
int SecondLargest_Better(const vector<int> &arr)
{
    int n = arr.size();
    if (n < 2) return -1;

    int largest = -1;
    for (int i = 0; i < n; i++)
    {
        if (arr[i] > largest)
            largest = arr[i];
    }

    int slargest = -1;
    for (int i = 0; i < n; i++)
    {
        if (arr[i] > slargest && arr[i] != largest)
            slargest = arr[i];
    }

    return slargest;
}

// 3. OPTIMAL APPROACH: Single-Pass Tracking
// Tracks largest and slargest simultaneously in one loop
// Time Complexity: O(N) | Space Complexity: O(1)
int SecondLargest_Optimal(const vector<int> &arr)
{
    int n = arr.size();
    if (n < 2) return -1;

    int largest = arr[0];
    int slargest = -1;

    for (int i = 1; i < n; i++)
    {
        if (arr[i] > largest)
        {
            slargest = largest;
            largest = arr[i];
        }
        else if (arr[i] < largest && arr[i] > slargest)
        {
            slargest = arr[i];
        }
    }

    return slargest;
}

int main()
{
    vector<int> vec;
    int len, temp_var;

    cout << "Enter the size of Array (>1) : ";
    cin >> len;

    if (len < 2)
    {
        cout << "INVALID LENGTH OF ARRAY, LENGTH SHOULD BE GREATER THAN 1.\n";
        return 0;
    }

    cout << "Enter the non-negative elements of Array (>= 0): ";
    for (int i = 0; i < len; i++)
    {
        cin >> temp_var;
        vec.push_back(temp_var);
    }

    int brute_res = SecondLargest_Brute(vec);
    int better_res = SecondLargest_Better(vec);
    int optimal_res = SecondLargest_Optimal(vec);

    if (optimal_res != -1)
    {
        cout << "\nSecond largest (Brute Force) : " << brute_res;
        cout << "\nSecond largest (Better)      : " << better_res;
        cout << "\nSecond largest (Optimal)     : " << optimal_res << "\n";
    }
    else
    {
        cout << "\nThere is no Second Largest Element.\n";
    }

    return 0;
}

/* 
  =============================================================================
  SECOND LARGEST ELEMENT (NON-NEGATIVE): COMPLEXITY & QUICK REVISION
  =============================================================================

  1. BRUTE FORCE (Sorting):
     - Idea            : Sort array ascending, scan backwards from `n-2` for first value `!= arr[n-1]`.
     - Time Complexity : O(N log N)
     - Space Complexity: O(N) copy space

  2. BETTER (Two Pass):
     - Idea            : Pass 1 finds `largest`. Pass 2 finds largest element strictly `< largest`.
     - Time Complexity : O(2N) = O(N)
     - Space Complexity: O(1)

  3. OPTIMAL (Single Pass):
     - Idea            : Maintain `largest` and `slargest` initialized to `-1` in one loop pass.
     - Time Complexity : O(N)
     - Space Complexity: O(1)

  4. KEY RULES TO REMEMBER:
     - Non-Negative Restriction: Default sentinel value `-1` safely represents non-existence of `slargest`.
     - Duplicate Check         : Condition `arr[i] < largest && arr[i] > slargest` prevents duplicate max elements from polluting second largest result.
  =============================================================================
*/