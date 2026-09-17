// Solves Reverse Pairs (nums[i] > 2 * nums[j] with i < j) using Brute Force O(N^2), User In-Merge Count O(N log N), and Decoupled Standard Optimal O(N log N).
#include <iostream>
#include <vector>
using namespace std;

// 1. USER ATTEMPT: Brute Force Dual Loop
// Time Complexity: O(N^2) | Space Complexity: O(1) auxiliary space
int reversePairs_User_BruteForce(vector<int>& nums) {
    int count = 0;
    int n = nums.size();
    for(int i = 0; i < n; i++)
     for(int j = i + 1; j < n; j++)
      if(nums[i] > 2 *(long)nums[j]) count++;
    return count;
}

// 2. USER OPTIMAL APPROACH: Divide & Conquer with In-Merge Counting
// Time Complexity: O(N log N) | Space Complexity: O(N) auxiliary space
class Solution_User {
public:
    int Merge(vector<int> &nums, int start, int mid, int end)
    {
        int cnt = 0;
        int left = start, right = mid + 1;
        vector<int> temp_vec;

        while(left <= mid && right <= end)
        {
          if(nums[left] > 2 *(long)nums[right])
          {
             cnt += mid - left + 1;
             right++;
          }
          else left++;
        }
        
        left = start, right = mid + 1;
        while(left <= mid && right <= end)
        {
            if(nums[left] > nums[right]){
                temp_vec.push_back(nums[right++]);
            }
            else temp_vec.push_back(nums[left++]);
        }
        while(left <= mid) temp_vec.push_back(nums[left++]);
        while(right <= end) temp_vec.push_back(nums[right++]);
        for(int i = start; i <= end; i++)
         nums[i] = temp_vec[i - start];
        return cnt;
    }
    int MergeSort(vector<int> &nums, int start, int end)
    {
        int cnt = 0;
        if(start == end) return cnt;
        int mid = (start + end) / 2;
        cnt += MergeSort(nums, start, mid);
        cnt += MergeSort(nums, mid + 1, end);
        cnt += Merge(nums, start, mid, end);
        return cnt;
    }
    int reversePairs(vector<int>& nums) {
        return MergeSort(nums, 0, nums.size() - 1);
    }
};

// 3. STANDARD OPTIMAL APPROACH: Decoupled CountPairs & Merge Routines
// Time Complexity: O(N log N) | Space Complexity: O(N) auxiliary space
class Solution_StandardOptimal {
public:
    int countPairs(vector<int>& nums, int low, int mid, int high) {
        int right = mid + 1;
        int cnt = 0;
        for (int i = low; i <= mid; i++) {
            while (right <= high && nums[i] > 2 * 1LL * nums[right]) {
                right++;
            }
            cnt += (right - (mid + 1));
        }
        return cnt;
    }

    void merge(vector<int>& nums, int low, int mid, int high) {
        vector<int> temp;
        int left = low, right = mid + 1;

        while (left <= mid && right <= high) {
            if (nums[left] <= nums[right]) {
                temp.push_back(nums[left++]);
            } else {
                temp.push_back(nums[right++]);
            }
        }

        while (left <= mid) temp.push_back(nums[left++]);
        while (right <= high) temp.push_back(nums[right++]);

        for (int i = low; i <= high; i++) {
            nums[i] = temp[i - low];
        }
    }

    int mergeSort(vector<int>& nums, int low, int high) {
        int cnt = 0;
        if (low >= high) return cnt;
        int mid = low + (high - low) / 2;

        cnt += mergeSort(nums, low, mid);
        cnt += mergeSort(nums, mid + 1, high);
        cnt += countPairs(nums, low, mid, high);
        merge(nums, low, mid, high);
        return cnt;
    }

    int reversePairs(vector<int>& nums) {
        if (nums.empty()) return 0;
        return mergeSort(nums, 0, nums.size() - 1);
    }
};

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
  REVERSE PAIRS: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM SUMMARY:
     - Given an integer array nums, return the number of reverse pairs.
     - A reverse pair is an index pair (i, j) such that:
         0 <= i < j < nums.length AND nums[i] > 2 * nums[j]

  2. WHY STANDARD INVERSION COUNTING CANNOT BE MERGED SIMULTANEOUSLY:
     - In standard inversions, the condition is nums[i] > nums[j][cite: 10].
     - Here, the condition is nums[i] > 2 * nums[j].
     - The element ordering used for merging (nums[i] vs nums[j]) does not match the threshold comparison (nums[i] vs 2 * nums[j]).
     - Hence, counting must be completed before or separately from merging.

  3. COUNTING COMPLEXITY:
     - Because both halves are individually sorted, the two-pointer count runs in O(N_left + N_right) = O(N).
     - Overall Time: O(N log N).
     - Space Complexity: O(N) auxiliary space for temp arrays during merge.

  4. OVERFLOW GUARD:
     - 2 * nums[j] can overflow 32-bit signed integer limits when nums[j] is large.
     - Always cast to 64-bit integer using `2 * 1LL * nums[j]` or `2 * (long long)nums[j]`.
  =============================================================================
*/