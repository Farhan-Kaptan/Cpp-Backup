// Solves Capacity To Ship Packages Within D Days (LeetCode 1011) using Binary Search on Answer Space [max(weights), sum(weights)].
#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

// 1. USER APPROACH: Post-Addition Threshold Check Validator
// Time Complexity: O(N * log(sum(weights) - max(weights))) | Space Complexity: O(1) auxiliary space
int required_Days_User(vector<int> &weights, int max_weight, int max_day)
{
    int cnt = 0, sum = 0;
    for(int it: weights)
    {
        sum += it;
        if(sum >= max_weight)
        {
            if(cnt > max_day) return cnt;
            if(sum == max_weight) sum = 0;
            else sum = it;
            cnt++;
        }
    }
    if(sum != 0) cnt++;
    return cnt;
}

int shipWithinDays_User(vector<int>& weights, int days) {
    int low = 1, ans = -1;
    for(int it: weights)
      low = max(low, it);
    long long high = accumulate(weights.begin(), weights.end(), 0LL);
    while(low <= high)
    { 
        int mid = (low + high) / 2;
        int req_days = required_Days_User(weights, mid, days);
        if(req_days <= days)
        {
            ans = mid;
            high = mid - 1;
        } 
        else 
        {
            low = mid + 1;
        }           
    }
    return ans;
}

// 2. STANDARD OPTIMAL APPROACH: Pre-Addition Greedy Packing + Overflow-Safe Binary Search
// Time Complexity: O(N * log(sum(weights) - max(weights))) | Space Complexity: O(1) auxiliary space
bool canShip(const vector<int>& weights, int capacity, int max_days) {
    int days_needed = 1;
    int current_load = 0;

    for (int weight : weights) {
        if (current_load + weight > capacity) {
            days_needed++;
            current_load = weight; // Place package into the next day's shipment
            if (days_needed > max_days) return false; // Early exit
        } else {
            current_load += weight;
        }
    }

    return days_needed <= max_days;
}

int shipWithinDays_StandardOptimal(const vector<int>& weights, int days) {
    int low = *max_element(weights.begin(), weights.end());
    long long high = accumulate(weights.begin(), weights.end(), 0LL);
    int ans = high;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (canShip(weights, mid, days)) {
            ans = mid;
            high = mid - 1; // Capacity is sufficient, try a smaller capacity
        } else {
            low = mid + 1;  // Cannot ship within `days`, must increase capacity
        }
    }

    return ans;
}

int main() {
    int n, days;
    cout << "Enter number of packages: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid package count.\n";
        return 0;
    }

    vector<int> weights(n);
    cout << "Enter package weights: ";
    for (int i = 0; i < n; i++) {
        cin >> weights[i];
    }

    cout << "Enter days limit: ";
    cin >> days;

    cout << "\nweights: [";
    for (int i = 0; i < n; i++) {
        cout << weights[i] << (i == n - 1 ? "" : ", ");
    }
    cout << "], days = " << days << "\n\n";

    int ans_user = shipWithinDays_User(weights, days);
    int ans_std  = shipWithinDays_StandardOptimal(weights, days);

    cout << "Min Capacity (User Approach)     : " << ans_user << "\n";
    cout << "Min Capacity (Standard Optimal)  : " << ans_std  << "\n";

    return 0;
}

/* 
  =============================================================================
  CAPACITY TO SHIP PACKAGES WITHIN D DAYS: QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM DEFINITION:
     - Packages must be shipped in the order given (no reordering allowed).
     - Each day, the ship loads packages up to its capacity weight limit.
     - Find the least ship weight capacity that allows all packages to be shipped within D days.

  2. SEARCH SPACE & MONOTONICITY:
     - Minimum possible capacity (`low`): `max(weights)`.
       The ship must be able to hold the single heaviest item, otherwise that package
       can never be shipped.
     - Maximum possible capacity (`high`): `sum(weights)`.
       With capacity = sum(weights), all packages can be shipped in exactly 1 day.
     - Monotonicity: Higher capacity means fewer (or equal) days. If capacity `C` satisfies
       `days <= D`, any capacity `> C` will also satisfy it.

  3. GREEDY DAY-COUNTING PATTERN:
     - Start on Day 1 (`days_needed = 1`).
     - Traverse weights sequentially:
         - If `current_load + weight > capacity`: start a new day (`days_needed++`),
           reset `current_load = weight`.
         - Otherwise: `current_load += weight`.

  4. COMPLEXITY:
     - Time Complexity: O(N * log(sum(weights) - max(weights)))
     - Space Complexity: O(1) auxiliary space.
  =============================================================================
*/