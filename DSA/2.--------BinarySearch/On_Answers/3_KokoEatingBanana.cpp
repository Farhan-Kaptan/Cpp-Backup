// Solves Koko Eating Bananas (LeetCode 875) using Binary Search on Answer Space [1, max(piles)].
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 1. USER APPROACH: Direct In-Loop Decrementing
// Time Complexity: O(N * log(max(piles))) | Space Complexity: O(1) auxiliary space
int minEatingSpeed_User(vector<int>& piles, int h) {
        int high = 0;
        for(int it: piles)
        {
            high = max(high, it);
        }

        int low = 1, mid, ans;
        while(low <= high)
        {
            mid = (low + high) / 2;
            int cnt = h;
            for(int it: piles)
            {
                cnt -= it / mid;
                if(it % mid) cnt--;
            }

            if(cnt >= 0) 
            {
                ans = mid;
                high = mid - 1;
            }
            else low = mid + 1;
        }
        return ans;
}

// 2. STANDARD OPTIMAL APPROACH: Dedicated Validator with 64-Bit Accumulator
// Time Complexity: O(N * log(max(piles))) | Space Complexity: O(1) auxiliary space
bool canEatAll(const vector<int>& piles, int speed, int h) {
    long long total_hours = 0;
    for (int pile : piles) {
        // Ceiling division: ceil(pile / speed) == (pile + speed - 1) / speed
        total_hours += (1LL * pile + speed - 1) / speed;
        // Early exit optimization: stop counting if already exceeded limit
        if (total_hours > h) return false;
    }
    return total_hours <= h;
}

int minEatingSpeed_StandardOptimal(vector<int>& piles, int h) {
    int low = 1;
    int high = *max_element(piles.begin(), piles.end());
    int ans = high;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (canEatAll(piles, mid, h)) {
            ans = mid;
            high = mid - 1; // Try finding a smaller feasible eating speed
        } else {
            low = mid + 1;  // Speed is too slow, must increase speed
        }
    }

    return ans;
}

int main() {
    int n, h;
    cout << "Enter number of piles: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid number of piles.\n";
        return 0;
    }

    vector<int> piles(n);
    cout << "Enter pile sizes: ";
    for (int i = 0; i < n; i++) {
        cin >> piles[i];
    }

    cout << "Enter available hours h: ";
    cin >> h;

    cout << "\nPiles: [";
    for (int i = 0; i < n; i++) {
        cout << piles[i] << (i == n - 1 ? "" : ", ");
    }
    cout << "], h = " << h << "\n\n";

    int ans_user = minEatingSpeed_User(piles, h);
    int ans_std  = minEatingSpeed_StandardOptimal(piles, h);

    cout << "Minimum Eating Speed (User Approach)     : " << ans_user << "\n";
    cout << "Minimum Eating Speed (Standard Optimal)  : " << ans_std << "\n";

    return 0;
}

/* 
  =============================================================================
  KOKO EATING BANANAS: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. PROBLEM DEFINITION:
     - Koko can decide her eating speed k (bananas/hour).
     - Each hour, she chooses a pile and eats up to k bananas from it.
     - If the pile has fewer than k bananas, she eats all of them and doesn't eat more that hour.
     - Return the minimum integer k such that she can eat all bananas within h hours.

  2. SEARCH SPACE & MONOTONICITY:
     - Minimum possible speed: `low = 1` (cannot eat 0 bananas/hour).
     - Maximum possible speed: `high = max(piles)` (eating more than max(piles) in an hour
       yields no speed advantage since she only eats from one pile per hour).
     - Monotonicity: If speed k is valid, any speed > k is also valid.
       If speed k is invalid, any speed < k is also invalid.

  3. ACCUMULATOR & OVERFLOW GUARD:
     - When testing small speeds (e.g., speed = 1), `pile / speed` can sum up to 10^13
       across large arrays. Always accumulate hours using `long long`.
     - An early check `if (total_hours > h) return false;` inside the loop skips
       unnecessary iterations.

  4. COMPLEXITY:
     - Time Complexity: O(N * log(max(piles))) — Binary search runs log(max(piles)) times,
       and each feasibility test scans the array of size N in O(N).
     - Space Complexity: O(1) auxiliary space.
  =============================================================================
*/