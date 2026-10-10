// Solves Minimum Number of Days to Make m Bouquets (LeetCode 1482) using Binary Search on Answer Space.
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 1. USER APPROACH: Two-Pointer Consecutive Window Validator + BS on Answer
// Time Complexity: O(N * log(max(bloomDay))) | Space Complexity: O(1) auxiliary space
int Ready_bouquets_cnt_User(vector<int> & bloomDay, int m, int k, int days)
{
    int left = 0, right = 0, cnt = 0;
    while(right < bloomDay.size())
    {
        if(bloomDay[right] <= days)
        { 
            if(right - left + 1 == k)
            {
                cnt++;
                left = right + 1;                    
            }
        }
        else left = right + 1;
        right++;
    }
    return cnt;
}

int minDays_User(vector<int>& bloomDay, int m, int k) {
    if(bloomDay.size() < (long long)m * k) return -1;
    int high = 0;
    for(int it: bloomDay)
       high = max(it, high);
    
    int low = 1, ans = -1;
    while(low <= high)
    {
        int mid = (low + high) / 2;
        int cnt = Ready_bouquets_cnt_User(bloomDay, m, k, mid);
        if(cnt >= m)
        {
            ans = mid;
            high = mid - 1;
        }
        else low = mid + 1;
    }
    return ans;
}

// 2. STANDARD OPTIMAL APPROACH: Single-Pass Streak Counter Validator + Overflow-Safe BS
// Time Complexity: O(N * log(max(bloomDay))) | Space Complexity: O(1) auxiliary space
bool canMakeBouquets(const vector<int>& bloomDay, int m, int k, int day) {
    int bouquets = 0;
    int consecutive_flowers = 0;

    for (int bloom : bloomDay) {
        if (bloom <= day) {
            consecutive_flowers++;
            if (consecutive_flowers == k) {
                bouquets++;
                consecutive_flowers = 0;
                if (bouquets >= m) return true; // Early exit once target count is reached
            }
        } else {
            consecutive_flowers = 0; // Streak broken
        }
    }
    return bouquets >= m;
}

int minDays_StandardOptimal(const vector<int>& bloomDay, int m, int k) {
    // Impossible if required flowers exceed total available flowers
    if ((long long)m * k > bloomDay.size()) return -1;

    int low = *min_element(bloomDay.begin(), bloomDay.end());
    int high = *max_element(bloomDay.begin(), bloomDay.end());
    int ans = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (canMakeBouquets(bloomDay, m, k, mid)) {
            ans = mid;
            high = mid - 1; // Try finding fewer days
        } else {
            low = mid + 1;  // Not enough bouquets formed, increase days
        }
    }

    return ans;
}

int main() {
    int n, m, k;
    cout << "Enter number of flowers in garden: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid garden size.\n";
        return 0;
    }

    vector<int> bloomDay(n);
    cout << "Enter bloom days: ";
    for (int i = 0; i < n; i++) {
        cin >> bloomDay[i];
    }

    cout << "Enter number of bouquets m: ";
    cin >> m;
    cout << "Enter adjacent flowers per bouquet k: ";
    cin >> k;

    cout << "\nbloomDay: [";
    for (int i = 0; i < n; i++) {
        cout << bloomDay[i] << (i == n - 1 ? "" : ", ");
    }
    cout << "], m = " << m << ", k = " << k << "\n\n";

    int ans_user = minDays_User(bloomDay, m, k);
    int ans_std  = minDays_StandardOptimal(bloomDay, m, k);

    cout << "Minimum Days (User Approach)     : " << ans_user << "\n";
    cout << "Minimum Days (Standard Optimal)  : " << ans_std << "\n";

    return 0;
}

/* 
  =============================================================================
  MINIMUM DAYS TO MAKE M BOUQUETS: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM DEFINITION:
     - You have `n` flowers where `bloomDay[i]` indicates when flower `i` blooms.
     - You need to make `m` bouquets using `k` adjacent flowers that have already bloomed.
     - Return the minimum number of days needed, or -1 if impossible.

  2. SEARCH SPACE & MONOTONICITY:
     - Minimum possible days: `min(bloomDay)` (no flowers can bloom before this day).
     - Maximum possible days: `max(bloomDay)` (all flowers bloom by this day).
     - Monotonicity: If `D` days are sufficient to make `m` bouquets, any day `> D`
       will also be sufficient since more (or equal) flowers will have bloomed.

  3. EDGE CASE:
     - If `(long long)m * k > bloomDay.size()`, making `m` bouquets of size `k` is
       physically impossible. Return -1 immediately.
     - Casting `m` or `k` to `long long` is mandatory to avoid 32-bit integer overflow.

  4. COMPLEXITY:
     - Time Complexity: O(N * log(max(bloomDay) - min(bloomDay)))
       - Search space range is `max(bloomDay) - min(bloomDay)`.
       - Validation takes O(N) per step.
     - Space Complexity: O(1) auxiliary space.
  =============================================================================
*/