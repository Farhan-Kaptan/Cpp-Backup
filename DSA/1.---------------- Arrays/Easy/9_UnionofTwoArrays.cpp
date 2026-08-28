// Finds the Union of two sorted arrays using Set (User Style) and Two-Pointer approaches.
#include <iostream>
#include <vector>
#include <set>
#include <algorithm>

using namespace std;

// 1. USER STYLE APPROACH 1 (std::set):
// Time Complexity: O((N + M) log(N + M)) | Space Complexity: O(N + M)
set<int> Union_UserStyle_Set(const vector<int> &vec_1, const vector<int> &vec_2)
{
    set<int> union_set;
    for (int i : vec_1)
    {
        union_set.insert(i);
    }
    for (int i : vec_2)
    {
        union_set.insert(i);
    }
    return union_set;
}

// 2. USER STYLE APPROACH 2 (Your Two-Pointer Approach, Fixed):
// Time Complexity: O(N + M) | Space Complexity: O(1) auxiliary
vector<int> Union_UserStyle_TwoPointer(const vector<int> &vec_1, const vector<int> &vec_2)
{
    vector<int> vec_union;
    size_t i = 0, j = 0;

    while (i < vec_1.size() && j < vec_2.size())
    {
        if (vec_1[i] < vec_2[j])
        {
            if (vec_union.empty() || vec_union.back() != vec_1[i])
                vec_union.push_back(vec_1[i]);
            i++;
        }
        else if (vec_2[j] < vec_1[i])
        {
            if (vec_union.empty() || vec_union.back() != vec_2[j])
                vec_union.push_back(vec_2[j]);
            j++;
        }
        else // vec_1[i] == vec_2[j]
        {
            if (vec_union.empty() || vec_union.back() != vec_1[i])
                vec_union.push_back(vec_1[i]);
            i++;
            j++; // Advance both pointers when values are equal
        }
    }

    // Process remaining elements of vec_1
    while (i < vec_1.size())
    {
        if (vec_union.empty() || vec_union.back() != vec_1[i])
            vec_union.push_back(vec_1[i]);
        i++;
    }

    // Process remaining elements of vec_2
    while (j < vec_2.size())
    {
        if (vec_union.empty() || vec_union.back() != vec_2[j])
            vec_union.push_back(vec_2[j]);
        j++;
    }

    return vec_union;
}

// 3. STANDARD OPTIMAL APPROACH (Condensed Two-Pointer):
// Time Complexity: O(N + M) | Space Complexity: O(1) auxiliary
vector<int> Union_StandardOptimal(const vector<int> &vec1, const vector<int> &vec2)
{
    int n1 = vec1.size();
    int n2 = vec2.size();
    int i = 0, j = 0;
    vector<int> result;

    while (i < n1 && j < n2)
    {
        if (vec1[i] <= vec2[j])
        {
            if (result.empty() || result.back() != vec1[i])
                result.push_back(vec1[i]);
            if (vec1[i] == vec2[j]) j++; // Advance j too if equal
            i++;
        }
        else
        {
            if (result.empty() || result.back() != vec2[j])
                result.push_back(vec2[j]);
            j++;
        }
    }

    while (i < n1)
    {
        if (result.empty() || result.back() != vec1[i])
            result.push_back(vec1[i]);
        i++;
    }

    while (j < n2)
    {
        if (result.empty() || result.back() != vec2[j])
            result.push_back(vec2[j]);
        j++;
    }

    return result;
}

int main()
{
    vector<int> vec1;
    int len1;
    cout << "\nEnter the length of Array 1 : ";
    cin >> len1;
    if (len1 <= 0)
    {
        cout << "Invalid Array Size.\n";
        return 0;
    }
    cout << "Enter the elements of Array 1 : ";
    for (int i = 0; i < len1; i++)
    {
        int temp_var;
        cin >> temp_var;
        vec1.push_back(temp_var);
    }

    vector<int> vec2;
    int len2;
    cout << "Enter the length of Array 2 : ";
    cin >> len2;
    if (len2 <= 0)
    {
        cout << "Invalid Array Size.\n";
        return 0;
    }
    cout << "Enter the elements of Array 2 : ";
    for (int i = 0; i < len2; i++)
    {
        int temp_var;
        cin >> temp_var;
        vec2.push_back(temp_var);
    }

    // Ensure inputs are sorted for Two-Pointer algorithm
    sort(vec1.begin(), vec1.end());
    sort(vec2.begin(), vec2.end());

    cout << "Array 1 : [";
    for (int i = 0; i < len1; i++)
    {
        cout << vec1[i] << (i == len1 - 1 ? "" : ", ");
    }
    cout << "]\n";

    cout << "Array 2 : [";
    for (int i = 0; i < len2; i++)
    {
        cout << vec2[i] << (i == len2 - 1 ? "" : ", ");
    }
    cout << "]\n";

    // Testing User Style Two-Pointer
    vector<int> union_vec = Union_UserStyle_TwoPointer(vec1, vec2);
    cout << "Union (User Style 2-Pointer) : [";
    for (size_t i = 0; i < union_vec.size(); i++)
    {
        cout << union_vec[i] << (i == union_vec.size() - 1 ? "" : ", ");
    }
    cout << "]\n";

    return 0;
}

/* 
  =============================================================================
  UNION OF TWO SORTED ARRAYS: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. USER STYLE (std::set):
     - Idea            : Insert all elements of both vectors into `std::set`.
     - Time Complexity : O((N + M) log(N + M))
     - Space Complexity: O(N + M)

  2. USER STYLE & STANDARD OPTIMAL (Two-Pointer Technique):
     - Idea            : Compare `vec_1[i]` and `vec_2[j]`. Add smaller value to output vector if not equal to `back()`. Advance pointers.
     - Time Complexity : O(N + M) [Single pass over both arrays]
     - Space Complexity: O(1) auxiliary space (excluding space for result vector)

  3. CRITICAL CODE GUARDS:
     - Empty Guard     : Always check `result.empty()` before checking `result.back()` to prevent crash.
     - Index Integrity : Keep array indices synchronized (`vec_1[i]` with `i`, `vec_2[j]` with `j`).
  =============================================================================
*/