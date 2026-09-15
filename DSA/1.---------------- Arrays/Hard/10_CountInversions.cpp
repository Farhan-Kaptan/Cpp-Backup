// Solves Count Inversions in an Array using Brute Force O(N^2), User Global-State Merge Sort O(N log N), and Standard Functional Merge Sort O(N log N).
#include <iostream>
#include <vector>
using namespace std;

// 1. USER ATTEMPT: Brute Force Dual Loop
// Time Complexity: O(N^2) | Space Complexity: O(1) auxiliary space
int inversionCount_User_BruteForce(vector<int> &arr) {
    int n = arr.size();
    int count = 0;
    for(int i = 0; i < n; i++)
    {
        for(int j = i + 1; j < n; j++)
        {
            if(arr[i] > arr[j]) count++;
        }
    }
      return count;  
    }

// 2. USER OPTIMAL APPROACH: Merge Sort with Global Counter
// Time Complexity: O(N log N) | Space Complexity: O(N) auxiliary space
 int count = 0;
    void Merge(vector<int> & arr, int start, int mid, int end)
    {
        int left = start;
        int right = mid + 1;
        vector<int> temp_arr;
        while(left <= mid && right <= end)
        {
            if(arr[left] <= arr[right]) temp_arr.push_back(arr[left++]);
            else
            {
                temp_arr.push_back(arr[right++]);
                count += mid - left + 1;
            }
        }
        while(left <= mid) 
            temp_arr.push_back(arr[left++]);
        while(right <= end)
            temp_arr.push_back(arr[right++]);
        for(int i = start; i <= end; i++) 
            arr[i] = temp_arr[i - start];
    }
    void MergeSort(vector<int>& arr, int start, int end)
    {
        if(start == end) return;
        int mid = (start + end) / 2;
        MergeSort(arr, start, mid);
        MergeSort(arr, mid + 1, end);
        Merge(arr, start, mid, end);
    }
    int inversionCount_User_MergeSort(vector<int> &arr) {
       MergeSort(arr, 0, arr.size() - 1);
       return count;
    }

// 3. STANDARD OPTIMAL APPROACH: Merge Sort without Global Count (Functional Return)
// Time Complexity: O(N log N) | Space Complexity: O(N) auxiliary space
    long long Merge_NoGlobal(vector<int> & arr, int start, int mid, int end)
    {
        int left = start;
        int right = mid + 1;
        vector<int> temp_arr;
        long long local_count = 0;
        while(left <= mid && right <= end)
        {
            if(arr[left] <= arr[right]) temp_arr.push_back(arr[left++]);
            else
            {
                temp_arr.push_back(arr[right++]);
                local_count += mid - left + 1;
            }
        }
        while(left <= mid) 
            temp_arr.push_back(arr[left++]);
        while(right <= end)
            temp_arr.push_back(arr[right++]);
        for(int i = start; i <= end; i++) 
            arr[i] = temp_arr[i - start];
        return local_count;
    }
    long long MergeSort_NoGlobal(vector<int>& arr, int start, int end)
    {
        long long local_count = 0;
        if(start >= end) return local_count;
        int mid = (start + end) / 2;
        local_count += MergeSort_NoGlobal(arr, start, mid);
        local_count += MergeSort_NoGlobal(arr, mid + 1, end);
        local_count += Merge_NoGlobal(arr, start, mid, end);
        return local_count;
    }
    long long inversionCount_StandardOptimal_NoGlobal(vector<int> &arr) {
       return MergeSort_NoGlobal(arr, 0, arr.size() - 1);
    }

int main() {
   vector<int> vec;
   int len;
   cout<<"Enter the length of Array : ";
   cin>>len;
   if(len<=0)
   {
     cout<<"Invalid Array Size.";
     return 0;
   }
   cout<<"Enter the elements of Array : ";
   for(int i=0 ; i<len;i++)
   {
     int temp_var;
     cin>>temp_var;
     vec.push_back(temp_var);
   }

   cout<<"Array : [";
   for(int i=0 ; i<len;i++)
   {
   if (i==len-1)
   {
   cout<<vec[i];
   break;
   }
   cout<<vec[i]<<", ";
   }
   cout<<"]"<<endl;


return 0;
}

/* 
  =============================================================================
  COUNT INVERSIONS: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM SUMMARY:
     - An inversion is defined as a pair of indices (i, j) such that i < j and arr[i] > arr[j].
     - Inversion count measures how far the array is from being sorted.

  2. KEY INTUITION (MERGE STEP):
     - In the Merge phase, both halves arr[start...mid] and arr[mid+1...end] are sorted.
     - If arr[left] > arr[right], all elements from left to mid are also strictly greater than arr[right].
     - Inversions contributed by this element: (mid - left + 1).

  3. APPROACH COMPARISONS:
     - Brute Force                   : O(N^2) time, O(1) space. Nested loops checking every pair.
     - User Merge Sort (Global Count): O(N log N) time, O(N) space. Uses global counter updated across recursive calls.
     - Standard Optimal (No Global)  : O(N log N) time, O(N) space. Accumulates and returns inversion count directly via recursion.
  =============================================================================
*/