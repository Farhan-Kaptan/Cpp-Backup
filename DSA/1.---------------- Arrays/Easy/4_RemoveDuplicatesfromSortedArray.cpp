// Removes duplicates in-place from an array using Brute Force, Better, and Optimal approaches.
#include <iostream>
#include <vector>
#include <set>
#include <algorithm>

using namespace std;

// 1. BRUTE FORCE APPROACH: Insert into std::set (auto-sorts and eliminates duplicates)
// Time Complexity: O(N log N) | Space Complexity: O(N)
int Duplicates_Remover_Br(vector<int> &vec)
{
    set<int> st;
    for (auto it : vec)
    {
        st.insert(it);
    }

    int i = 0;
    for (auto it = st.begin(); it != st.end(); ++it)
    {
        vec[i++] = *it;
    }
    return st.size();
}

// 2. BETTER APPROACH (MineStyle): Using vec.erase() on adjacent duplicates
// Time Complexity: O(N^2) due to vector element shifting | Space Complexity: O(1)
int Duplicates_Remover_MineStyle(vector<int> &vec)
{
    sort(vec.begin(), vec.end());
    int i = 1;
    while (i < vec.size())
    {
        if (vec[i - 1] == vec[i])
            vec.erase(vec.begin() + i);
        else 
            i++;
    }
    return vec.size();
}

// 3. OPTIMAL APPROACH: Two-Pointer Technique (In-Place modification)
// Time Complexity: O(N log N) with sort, O(N) for linear pass | Space Complexity: O(1)
int duplicates_remover_op(vector<int> &vec)
{
    if (vec.empty()) return 0;

    sort(vec.begin(), vec.end());

    int i = 0, j = 1;
    while (j < vec.size())
    {
        if (vec[i] != vec[j])
        {
            vec[++i] = vec[j];
        }
        j++;
    }
    return i + 1;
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

    // Call optimal function once and store unique element count
    int unique_count = duplicates_remover_op(vec);

    cout << "Sorted Array without Duplicates : ";
    for (int i = 0; i < unique_count; i++)
    {
        cout << vec[i] << " ";
    }
    cout << "\n";

    return 0;
}

/* 
  =============================================================================
  REMOVE DUPLICATES FROM SORTED ARRAY: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. BRUTE FORCE APPROACH (Set Data Structure):
     - Idea            : Insert elements into `std::set` (O(log N) per insert). Copy back to vector.
     - Time Complexity : O(N log N)
     - Space Complexity: O(N) auxiliary space.

  2. BETTER APPROACH (MineStyle - Erase Shifting):
     - Idea            : Sort array first. Loop through adjacent elements and use `vec.erase()` on matches.
     - Time Complexity : O(N^2) [Due to linear memory shift overhead of `vec.erase()`].
     - Space Complexity: O(1)

  3. OPTIMAL APPROACH (Two-Pointer Technique):
     - Idea            : Pointer `i` tracks last unique position. Pointer `j` searches ahead for new distinct values.
                         When `vec[i] != vec[j]`, execute `vec[++i] = vec[j]`.
     - Time Complexity : O(N) [Single linear traversal after sorting].
     - Space Complexity: O(1) [In-place array modification].

  4. KEY RULES TO REMEMBER:
     - Loop Guard      : Never place modifying functions inside a `for` loop condition (`i < function(vec)`).
     - Unique Boundary : Values beyond index `i` contain overwritten trailing duplicate values.
  =============================================================================
*/