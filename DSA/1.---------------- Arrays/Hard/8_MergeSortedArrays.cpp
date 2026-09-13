// Solves Merge Sorted Arrays across LeetCode 88 (pre-allocated buffer) and GFG/Coding Ninjas (disjoint arrays in O(1) space).
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// =============================================================================
// VARIETY 1: LEETCODE 88 (Merge into nums1 with pre-allocated buffer)
// =============================================================================

// 1. USER APPROACH: Auxiliary Vector Merge
// Time Complexity: O(m + n) | Space Complexity: O(m + n) auxiliary space
void merge_User_AuxiliaryVector(vector<int>& nums1, int m, vector<int>& nums2, int n)
{
    vector<int> ans;
    int i = 0, j = 0;

    while (i < m && j < n)
    {
        if (nums1[i] < nums2[j])
            ans.push_back(nums1[i++]);
        else
            ans.push_back(nums2[j++]);
    }

    while (i < m)
        ans.push_back(nums1[i++]);
    while (j < n)
        ans.push_back(nums2[j++]);

    nums1 = ans;
}

// 2. STANDARD TEXTBOOK OPTIMAL: Three Pointers (Back-to-Front In-Place)
// Time Complexity: O(m + n) | Space Complexity: O(1) auxiliary space
void merge_StandardOptimal_ReverseThreePointers(vector<int>& nums1, int m, vector<int>& nums2, int n)
{
    int i = m - 1;     // Last valid element of nums1
    int j = n - 1;     // Last element of nums2
    int k = m + n - 1; // Last insertion index of nums1

    while (i >= 0 && j >= 0)
    {
        if (nums1[i] > nums2[j])
            nums1[k--] = nums1[i--];
        else
            nums1[k--] = nums2[j--];
    }

    // Copy remaining elements of nums2 (if any)
    while (j >= 0)
        nums1[k--] = nums2[j--];

    // Note: Elements remaining in nums1 are already in their correct places!
}

// =============================================================================
// VARIETY 2: GFG / CODING NINJAS (Merge two separate arrays without extra space)
// =============================================================================

// 3. USER OPTIMAL APPROACH (Variety 2A): Swap Greatest and Smallest + Re-sort
// Time Complexity: O(min(n, m)) + O(n log n) + O(m log m) | Space Complexity: O(1) auxiliary space
void mergeArrays_User_SwapAndSort(vector<int>& a, vector<int>& b)
{
    int n = a.size(), m = b.size();
    int left = n - 1, right = 0;

    while (left >= 0 && right < m)
    {
        if (a[left] > b[right])
            swap(a[left], b[right]);
        else
            break;

        left--, right++;
    }

    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
}

// 4. USER / STANDARD OPTIMAL APPROACH (Variety 2B): Shell Sort Gap Method
// Time Complexity: O((n + m) log(n + m)) | Space Complexity: O(1) auxiliary space
void mergeArrays_User_GapMethod(vector<int>& a, vector<int>& b)
{
    int n = a.size(), m = b.size();
    int len = n + m;
    int gap = (len / 2) + (len % 2);

    while (true)
    {
        int left = 0, right = gap;

        while (right < len)
        {
            // Case 1: Both pointers are in array 'a'
            if (right < n)
            {
                if (a[left] > a[right])
                    swap(a[left], a[right]);
            }
            // Case 2: 'left' is in array 'a', 'right' is in array 'b'
            else if (left < n && right >= n)
            {
                if (a[left] > b[right - n])
                    swap(a[left], b[right - n]);
            }
            // Case 3: Both pointers are in array 'b'
            else
            {
                if (b[left - n] > b[right - n])
                    swap(b[left - n], b[right - n]);
            }

            left++, right++;
        }

        if (gap <= 1)
            break;

        gap = (gap / 2) + (gap % 2);
    }
}

void printArray(const string& name, const vector<int>& arr)
{
    cout << name << " : [";
    for (size_t i = 0; i < arr.size(); i++)
    {
        cout << arr[i] << (i == arr.size() - 1 ? "" : ", ");
    }
    cout << "]\n";
}

int main()
{
    int n, m;
    cout << "Enter size of array A: ";
    cin >> n;
    cout << "Enter size of array B: ";
    cin >> m;

    if (n <= 0 || m <= 0)
    {
        cout << "Invalid Array Size.\n";
        return 0;
    }

    vector<int> a(n), b(m);
    cout << "Enter elements of sorted array A: ";
    for (int i = 0; i < n; i++)
        cin >> a[i];

    cout << "Enter elements of sorted array B: ";
    for (int i = 0; i < m; i++)
        cin >> b[i];

    cout << "\n--- Before Merging ---\n";
    printArray("Array A", a);
    printArray("Array B", b);

    // Testing Gap Method (O(1) space)
    mergeArrays_User_GapMethod(a, b);

    cout << "\n--- After Merging (Gap Method) ---\n";
    printArray("Array A", a);
    printArray("Array B", b);

    return 0;
}

/* 
  =============================================================================
  MERGE SORTED ARRAYS: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM VARIATION 1 (LeetCode 88):
     - Inputs: `nums1` has size `m + n` with trailing 0s, `nums2` has size `n`[cite: 8].
     - Auxiliary Vector : O(m + n) time, O(m + n) space[cite: 8]. Uses temporary vector and copies back[cite: 8].
     - Reverse 3-Pointer: O(m + n) time, O(1) space. Starts filling from index `m + n - 1` backward to prevent overwriting unmerged elements in `nums1`.

  2. PROBLEM VARIATION 2 (GFG / Disjoint Arrays Without Extra Space):
     - Inputs: Two separate arrays `a` of size `n` and `b` of size `m`[cite: 8].
     - Constraint: Space must be strictly O(1) auxiliary[cite: 8].

  3. SWAP AND SORT METHOD:
     - Compare the largest in `a` (`a[left]`) with smallest in `b` (`b[right]`)[cite: 8].
     - If `a[left] > b[right]`, swap them and move inward (`left--`, `right++`)[cite: 8].
     - Once condition fails, sort both arrays independently[cite: 8].
     - Complexity: O(min(n, m)) + O(n log n) + O(m log m) time, O(1) auxiliary space[cite: 8].

  4. GAP METHOD (SHELL SORT ALGORITHM):
     - Initial Gap: `ceil((n + m) / 2)`[cite: 8].
     - Slide two pointers spaced `gap` units apart across the virtual combined array[cite: 8]:
         - Both in A: indices `(left, right)`[cite: 8]
         - Across A and B: indices `(left, right - n)`[cite: 8]
         - Both in B: indices `(left - n, right - n)`[cite: 8]
     - Reduce gap by half (`ceil(gap / 2)`) each cycle until `gap == 1` is completed[cite: 8].
     - Complexity: O((n + m) log(n + m)) time, O(1) auxiliary space[cite: 8].
  =============================================================================
*/