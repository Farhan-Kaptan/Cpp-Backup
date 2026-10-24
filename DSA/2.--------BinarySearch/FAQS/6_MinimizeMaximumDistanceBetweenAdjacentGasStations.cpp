// Solves Minimize Max Distance to Gas Station (LeetCode 774 / GFG)
// 1. Approach 1: Greedy Linear Search - O(k * n) Time | O(n) Space
// 2. Approach 2: Max-Heap (Priority Queue) Simulation - O(n log n + k log n) Time | O(n) Space
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

// 1. GREEDY LINEAR SCAN
// Time Complexity: O(k * n) | Space Complexity: O(n)
double minMaxDist_Brute(vector<int> &stations, int k) {
    int n = stations.size();
    vector<int> new_stations(n - 1, 0);

    for (int i = 1; i <= k; i++) {
        int max_gap_index = 0;
        double max_gap = 0;

        for (int j = 0; j < n - 1; j++) {
            int diff = stations[j + 1] - stations[j];
            double new_gap = (double)diff / (new_stations[j] + 1);
            if (new_gap > max_gap) {
                max_gap = new_gap;
                max_gap_index = j;
            }
        }
        new_stations[max_gap_index]++;
    }

    double max_gap = 0;
    for (int i = 0; i < n - 1; i++) {
        double gap = (double)(stations[i + 1] - stations[i]) / (new_stations[i] + 1);
        max_gap = max(max_gap, gap);
    }
    return max_gap;
}

// 2. MAX-HEAP (PRIORITY QUEUE) SIMULATION
// Time Complexity: O((n + k) log n) | Space Complexity: O(n)
double minMaxDist_Heap(vector<int> &stations, int k) {
    int n = stations.size();
    vector<int> new_stations(n - 1, 0);

    // Max-heap stores pairs: {current_partition_length, original_interval_index}
    priority_queue<pair<double, int>> pr;
    for (int i = 0; i < n - 1; i++) {
        pr.push({(double)(stations[i + 1] - stations[i]), i});
    }

    for (int i = 1; i <= k; i++) {
        int index = pr.top().second;
        pr.pop();

        new_stations[index]++;
        double new_gap = (double)(stations[index + 1] - stations[index]) / (new_stations[index] + 1);
        pr.push({new_gap, index});
    }

    // The top of the max-heap is guaranteed to be the largest section
    return pr.top().first;
}

int main() {
    vector<int> stations = {1, 2, 3, 4, 5, 6, 7};
    int k = 6;

    cout << "Stations: [1, 2, 3, 4, 5, 6, 7], k = " << k << "\n\n";
    cout << "Min Max Dist (Brute Scan) : " << minMaxDist_Brute(stations, k) << "\n";
    cout << "Min Max Dist (Max-Heap)   : " << minMaxDist_Heap(stations, k) << "\n";

    return 0;
}