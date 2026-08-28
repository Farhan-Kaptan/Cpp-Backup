#include <iostream>
#include <vector>
#include <unordered_map>
#include <map>

using namespace std;

int main() 
{
    // Sample array with positive, negative, and large values
    int arr[] = {1, 6, 3, 2, 4, 6, 1, 1, -5, 1000000};
    int n = sizeof(arr) / sizeof(arr[0]);

    int len;
    cout << "How many numbers count you want : ";
    cin >> len;

    vector<int> inputnum(len);
    cout << "Enter the numbers whose count you want : ";
    for (int i = 0; i < len; i++)
    {
        cin >> inputnum[i];
    }

    cout << "\n/------------------- 1. WITHOUT HASHING O(Q * N) -------------------/\n";
    for (int i = 0; i < len; i++)
    {
        int count = 0;
        for (int j = 0; j < n; j++)
        {
            if (arr[j] == inputnum[i]) 
                count++;
        }
        cout << inputnum[i] << " is " << count << " times in Array.\n";
    }

    cout << "\n/------------------- 2. ARRAY HASHING O(N + Q) -------------------/\n";
    int hash[20] = {0}; 
    for (int i = 0; i < n; i++)
    {
        if (arr[i] >= 0 && arr[i] < 20)
            hash[arr[i]]++;
    }

    for (int i = 0; i < len; i++)
    {
        if (inputnum[i] >= 0 && inputnum[i] < 20)
            cout << inputnum[i] << " is " << hash[inputnum[i]] << " times in Array.\n";
        else
            cout << inputnum[i] << " is out of fixed hash range.\n";
    }

    cout << "\n/-------------- 3. UNORDERED MAP HASHING O(N + Q) Avg --------------/\n";
    unordered_map<int, int> mpp;

    // Precomputation: O(N) average time
    for (int i = 0; i < n; i++)
    {
        mpp[arr[i]]++;
    }

    // Fetch / Query: O(1) average time per lookup
    for (int i = 0; i < len; i++)
    {
        cout << inputnum[i] << " is " << mpp[inputnum[i]] << " times in Array.\n";
    }

    return 0;
}

/* 
  =============================================================================
  REVISION NOTES: Map Hashing vs. Array Hashing
  =============================================================================

  1. WHY USE MAPS FOR HASHING?
     - Unlimited range (handles 10^9, -10^9, etc.) without out-of-bound errors.
     - Dynamic allocation (only stores keys that actually occur).

  2. MAP vs UNORDERED_MAP:
     -------------------------------------------------------------------------
     Property           | std::map                 | std::unordered_map
     -------------------------------------------------------------------------
     Underlying Structure| Red-Black Tree (BST)     | Hash Table
     Key Order          | Sorted                   | Unordered / Random
     Time Complexity    | O(log N) for all cases   | O(1) avg, O(N) worst case
     -------------------------------------------------------------------------

  3. COMPLEXITY COMPARISON FOR FREQUENCY COUNT:
     - Brute-Force      : Time O(Q * N) | Space O(1)[cite: 10]
     - Array Hashing    : Time O(N + Q) | Space O(Max_Element) fixed[cite: 10]
     - Unordered Map    : Time O(N + Q) | Space O(Unique_Elements)[cite: 10]
  =============================================================================
*/