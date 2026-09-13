// Solves Count of Subarrays with Given XOR K using Brute Force O(N^3), Better O(N^2), and Optimal Prefix XOR + Hash Map O(N).
#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

// 1. ABSOLUTE BRUTE FORCE APPROACH: Triple Loop Subarray XOR Calculation
// Time Complexity: O(N^3) | Space Complexity: O(1) auxiliary space
long subarrayXor_BruteForce(vector<int> &arr, int k)
{
    long count = 0;
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        for (int j = i; j < n; j++)
        {
            int result = 0;
            for (int k = i; k <= j; k++)
                result = result ^ arr[k];

            if (result == k)
                count++;
        }
    }
    return count;
}

// 2. BETTER APPROACH: Running Cumulative XOR Dual Loop
// Time Complexity: O(N^2) | Space Complexity: O(1) auxiliary space
long subarrayXor_Better_RunningXOR(vector<int> &arr, int k)
{
    long count = 0;
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        int result = 0;
        for (int j = i; j < n; j++)
        {
            result = result ^ arr[j];
            if (result == k)
                count++;
        }
    }
    return count;
}

// 3. OPTIMAL APPROACH (Variety 1 - Find Check): Prefix XOR + Hash Map Lookup
// Time Complexity: O(N) average | Space Complexity: O(N) auxiliary space
long subarrayXor_Optimal_MapFind(vector<int> &arr, int k)
{
    long count = 0;
    int n = arr.size();
    int XOR = 0;
    unordered_map<int, int> hash_mp;
    hash_mp[0] = 1;

    for (int i = 0; i < n; i++)
    {
        XOR = XOR ^ arr[i];
        if (hash_mp.find(XOR ^ k) != hash_mp.end())
            count += hash_mp[XOR ^ k];

        hash_mp[XOR]++;
    }
    return count;
}

// 4. OPTIMAL APPROACH (Variety 2 - Direct Subscript): Prefix XOR + Direct Map Increment
// Time Complexity: O(N) average | Space Complexity: O(N) auxiliary space
long subarrayXor_Optimal_DirectSubscript(vector<int> &arr, int k)
{
    long count = 0;
    int n = arr.size();
    int XOR = 0;
    unordered_map<int, int> hash_mp;
    hash_mp[0] = 1;

    for (int i = 0; i < n; i++)
    {
        XOR = XOR ^ arr[i];
        count += hash_mp[XOR ^ k];
        hash_mp[XOR]++;
    }
    return count;
}

int main()
{
    vector<int> vec;
    int len, k;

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

    cout << "Enter target XOR value (k) : ";
    cin >> k;

    cout << "\nArray : [";
    for (int i = 0; i < len; i++)
    {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n\n";

    long total_subarrays = subarrayXor_Optimal_DirectSubscript(vec, k);
    cout << "Total subarrays with XOR " << k << " : " << total_subarrays << "\n";

    return 0;
}

/* 
  =============================================================================
  COUNT SUBARRAYS WITH GIVEN XOR K: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. MATHEMATICAL PROPERTY:
     - Let prefix XOR up to index i be `XR`[cite: 8].
     - If a subarray ending at i has XOR sum `k`, then the prefix XOR before this subarray must be `x` such that:
         x ^ k = XR  ==>  x = XR ^ k[cite: 8]
     - Therefore, the number of subarrays ending at index i with XOR equal to k is the count of times `XR ^ k` has occurred as a prefix XOR so far[cite: 8].

  2. APPROACH COMPARISONS:
     - Brute Force       : O(N^3) time, O(1) auxiliary space[cite: 8]. Generates all (i, j) boundaries and iterates through elements to find XOR sum[cite: 8].
     - Better Dual Loop  : O(N^2) time, O(1) auxiliary space[cite: 8]. Maintains a running XOR sum as j moves forward from i[cite: 8].
     - Prefix Hash Map   : O(N) average time, O(N) auxiliary space[cite: 8]. Tracks frequency of prefix XOR values in an unordered_map[cite: 8].

  3. BASE CASE INITIALIZATION:
     - `hash_mp[0] = 1` is strictly required to handle subarrays that start from index 0 whose entire prefix XOR equals k[cite: 8].

  4. DIRECT SUBSCRIPT vs FIND:
     - `hash_mp.find(XOR ^ k)` checks existence before access[cite: 8].
     - `hash_mp[XOR ^ k]` directly accesses/creates key initialized to 0 if not present, which yields identical behavior for counting[cite: 8].
  =============================================================================
*/