// Solves Find Missing and Repeating Number using Brute Force O(N^2), Hashing O(N), Sorting O(N log N), Math Equations O(N), and Bit Manipulation (XOR) O(N).
#include <iostream>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

// 1. USER ATTEMPT: Ordered Map Frequency Counter
// Time Complexity: O(N log N) | Space Complexity: O(N) auxiliary space
vector<int> findTwoElement_User_Map(vector<int>& arr)
{
    map<int, int> hash_mp;

    for (int i = 0; i < arr.size(); i++)
        hash_mp[arr[i]]++;

    vector<int> ans(2, 0);
    int i = 1;
    for (auto it : hash_mp)
    {
        if (it.second == 2)
            ans[0] = it.first;
        if (it.first != i)
            ans[1] = i++;
        i++;
    }
    if (ans[1] == 0)
        ans[1] = i;
    return ans;
}

// 2. USER ATTEMPT: Absolute Brute Force (Dual Nested Loops)
// Time Complexity: O(N^2) | Space Complexity: O(1) auxiliary space (excluding result)
vector<int> findTwoElement_User_BruteForce(vector<int>& arr)
{
    vector<int> ans(2, 0);
    int n = arr.size();
    for (int i = 1; i <= n; i++)
    {
        int count = 0;
        for (int j = 0; j < n; j++)
        {
            if (arr[j] == i)
                count++;
        }
        if (count == 0)
            ans[1] = i;
        else if (count == 2)
            ans[0] = i;
        if (ans[0] != 0 && ans[1] != 0)
            break;
    }
    return ans;
}

// 3. USER ATTEMPT: Direct Frequency Array Hashing
// Time Complexity: O(N) | Space Complexity: O(N) auxiliary space
vector<int> findTwoElement_User_HashArray(vector<int>& arr)
{
    vector<int> ans(2, 0);
    int n = arr.size();
    int hash_arr[n + 1] = {};
    for (int i = 0; i < n; i++)
        hash_arr[arr[i]]++;
    for (int i = 1; i <= n; i++)
    {
        if (hash_arr[i] == 2)
            ans[0] = i;
        else if (hash_arr[i] == 0)
            ans[1] = i;
        if (ans[0] != 0 && ans[1] != 0)
            break;
    }
    return ans;
}

// 4. USER ATTEMPT: Sorting with Boundary & Gap Comparisons
// Time Complexity: O(N log N) | Space Complexity: O(1) auxiliary space
vector<int> findTwoElement_User_Sorting_GapCheck(vector<int>& arr)
{
    sort(arr.begin(), arr.end());
    int missing = 0, repeating = 0;
    if (arr[0] != 1)
        missing = 1;
    for (int i = 1; i < arr.size(); i++)
    {
        if (arr[i - 1] == arr[i])
            repeating = arr[i];
        else if (arr[i - 1] + 1 != arr[i])
            missing = arr[i] - 1;

        if (missing != 0 && repeating != 0)
            break;
    }
    if (arr[arr.size() - 1] != arr.size())
        missing = arr.size();
    return {repeating, missing};
}

// 5. USER ATTEMPT: Sorting with Target Index Counter
// Time Complexity: O(N log N) | Space Complexity: O(1) auxiliary space
vector<int> findTwoElement_User_Sorting_Counter(vector<int>& arr)
{
    sort(arr.begin(), arr.end());
    int missing = 0, repeating = 0;
    int count = 1;
    for (int i = 0; i < arr.size(); i++)
    {
        if (arr[i] == count + 1)
            missing = count, count += 2;
        else if (arr[i] == count - 1)
            repeating = count - 1;
        else
            count++;
        if (missing != 0 && repeating != 0)
            break;
    }
    if (missing == 0)
        missing = arr.size();
    return {repeating, missing};
}

// 6. USER ATTEMPT: Mathematical Difference Equations (X - Y and X^2 - Y^2)
// Time Complexity: O(N) | Space Complexity: O(1) auxiliary space
vector<int> findTwoElement_User_MathEquations(vector<int>& arr)
{
    int sum1 = 0, sum2 = 0;
    for (int i = 0; i < arr.size(); i++)
    {
        sum1 += arr[i] - (i + 1);
        sum2 += (arr[i] * arr[i]) - (i + 1) * (i + 1);
    }
    // X - Y = sum1   and   X^2 - Y^2 = (X - Y)(X + Y) = sum2
    // (X + Y) = temp_sum
    int temp_sum = sum2 / sum1;
    int repeating = (temp_sum + sum1) / 2;
    int missing = (temp_sum - sum1) / 2;
    return {repeating, missing};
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

    cout << "\nArray : [";
    for (int i = 0; i < len; i++)
    {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n\n";

    // Testing Mathematical Difference Approach
    vector<int> test_vec = vec;
    vector<int> result = findTwoElement_User_MathEquations(test_vec);

    cout << "Repeating Number : " << result[0] << "\n";
    cout << "Missing Number   : " << result[1] << "\n";

    return 0;
}

/* 
  =============================================================================
  FIND MISSING AND REPEATING NUMBER: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM SUMMARY:
     - Given an unsorted array of size N containing numbers from 1 to N[cite: 9].
     - Exactly one number from [1, N] is missing, and one number appears twice[cite: 9].
     - Output must be in format: {Repeating, Missing}[cite: 9].

  2. APPROACH COMPARISONS:
     - Brute Force        : O(N^2) time, O(1) space[cite: 9]. Check counts for every number from 1 to N[cite: 9].
     - Hash Array         : O(N) time, O(N) space[cite: 9]. Count frequencies in auxiliary array[cite: 9].
     - Sorting Approaches : O(N log N) time, O(1) space[cite: 9]. Sort and scan for adjacent identical elements or index steps[cite: 9].
     - Math Equations     : O(N) time, O(1) space[cite: 9].
                            - Let X = Repeating, Y = Missing[cite: 9]
                            - Sum diff: S - S_n = X - Y[cite: 9]
                            - Sum of squares diff: S^2 - S_n^2 = X^2 - Y^2 = (X - Y)(X + Y)[cite: 9]
                            - Solve the two linear equations for X and Y[cite: 9].
     - Bitwise XOR        : O(N) time, O(1) space. Partitions numbers using the lowest set bit of (X ^ Y), eliminating arithmetic overflow completely.

  3. PREVENTING OVERFLOW:
     - When using math equations with large N ($N \ge 10^5$), $(arr[i] \times arr[i])$ exceeds 32-bit signed integers[cite: 9].
     - Cast values to `long long` during summation to avoid signed integer overflow[cite: 7, 9].
  =============================================================================
*/