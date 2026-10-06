// Solves Count Frequency of a Number in a Sorted Array using:
// 1. User Scoped Binary Search O(log N)
// 2. Standard Decoupled Lower Bound / Upper Bound O(log N)
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 1. USER APPROACH: Initial Target Hit with Scoped LB and UB
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
class Solution_UserScoped {
  public:
    int LB(vector<int> &arr, int low, int high, int target)
    {
        int lower_bound = high;
        while(low <= high)
        {
            int mid = low + (high - low) / 2;
            if(arr[mid] >= target)
            {
                lower_bound = mid;
                high = mid - 1;
            }
            else
              low = mid + 1;
        }
        return lower_bound;
    }

    int UB(vector<int> &arr, int low, int high, int target)
    {
        int upper_bound = high + 1;
        while(low <= high)
        {
            int mid = low + (high - low) / 2;
            if(arr[mid] > target)
            {
                upper_bound = mid;
                high = mid - 1;
            }
            else
              low = mid + 1;
        }
        return upper_bound;
    }
    
    int countFreq(vector<int>& arr, int target) {
     int low = 0, high = arr.size() - 1;
     while(low <= high)
     {
        int mid = low + (high - low) / 2;
        if(arr[mid] == target)
        {
            int lower_bound = LB(arr, low, mid, target);
            int upper_bound = UB(arr, mid, high, target);
            return upper_bound - lower_bound;
        }
        else if(arr[mid] > target)
          high = mid - 1;
        else 
          low = mid + 1;
     }
     return 0;
    }
};

// 2. STANDARD OPTIMAL APPROACH: Decoupled Full-Range Lower & Upper Bound
// Time Complexity: O(log N) | Space Complexity: O(1) auxiliary space
class Solution_StandardOptimal {
  private:
    int lowerBound(const vector<int>& arr, int target) {
        int low = 0, high = (int)arr.size() - 1;
        int ans = arr.size();
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (arr[mid] >= target) {
                ans = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }
        return ans;
    }

    int upperBound(const vector<int>& arr, int target) {
        int low = 0, high = (int)arr.size() - 1;
        int ans = arr.size();
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (arr[mid] > target) {
                ans = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }
        return ans;
    }

  public:
    int countFreq(const vector<int>& arr, int target) {
        int lb = lowerBound(arr, target);

        // Target does not exist in the array
        if (lb == arr.size() || arr[lb] != target) {
            return 0;
        }

        int ub = upperBound(arr, target);
        return ub - lb;
    }
};

int main() {
    vector<int> vec;
    int len, target;

    cout << "Enter the length of Sorted Array : ";
    cin >> len;

    if (len <= 0) {
        cout << "Invalid Array Size.\n";
        return 0;
    }

    cout << "Enter the elements of Sorted Array : ";
    for (int i = 0; i < len; i++) {
        int temp_var;
        cin >> temp_var;
        vec.push_back(temp_var);
    }

    cout << "Enter target value : ";
    cin >> target;

    cout << "\nArray : [";
    for (int i = 0; i < len; i++) {
        cout << vec[i] << (i == len - 1 ? "" : ", ");
    }
    cout << "]\n\n";

    Solution_UserScoped sol_user;
    Solution_StandardOptimal sol_std;

    int count_user = sol_user.countFreq(vec, target);
    int count_std = sol_std.countFreq(vec, target);

    cout << "Frequency (User Scoped Approach)    : " << count_user << "\n";
    cout << "Frequency (Standard Optimal Approach): " << count_std  << "\n";

    return 0;
}

/* 
  =============================================================================
  COUNT FREQUENCY IN SORTED ARRAY: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. FORMULA:
     - Count = UpperBound(target) - LowerBound(target)
     - LowerBound = First element >= target.
     - UpperBound = First element > target.

  2. SUMMARY OF TRADEOFFS:
     - User Scoped: Runs faster once target is found because the remaining search intervals
       are already halved/reduced.
     - Standard: Reuses generic lowerBound and upperBound helper routines without needing
       specialized interval scoping parameters.
  =============================================================================
*/