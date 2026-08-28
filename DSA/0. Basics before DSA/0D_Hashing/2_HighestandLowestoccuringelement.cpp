#include <bits/stdc++.h>

using namespace std;

void Frequencyfunc(const vector<int>& vec)
{
    if (vec.empty()) 
    {
        cout << "Array is empty!\n";
        return;
    }

    // 1. Display Array
    cout << "Array : [";
    for (size_t i = 0; i < vec.size(); i++)
    {
        cout << vec[i];
        if (i != vec.size() - 1) 
            cout << ", ";
    }
    cout << "]\n";

    // 2. Build Frequency Map
    unordered_map<int, int> hash;
    for (int num : vec)
    {
        hash[num]++;
    }

    // 3. Track Highest and Lowest Frequency in a SINGLE Pass
    // Initialize both maxPr and minPr with the first key-value pair of the map
    pair<int, int> maxPr = *hash.begin();
    pair<int, int> minPr = *hash.begin();

    for (const auto& it : hash)
    {
        // Update Highest Frequency
        if (it.second > maxPr.second)
        {
            maxPr = it;
        }
        // Update Lowest Frequency
        if (it.second < minPr.second)
        {
            minPr = it;
        }
    }

    // 4. Output Results with clean line breaks
    cout << "The highest frequency is of " << maxPr.first << " which is " << maxPr.second << endl;
    cout << "The lowest frequency is of " << minPr.first << " which is " << minPr.second << endl;
}

int main() 
{
    vector<int> vec;
    int arr_size, temp_var;

    cout << "Enter the size of Array : ";
    cin >> arr_size; 

    cout << "Enter the elements of Array : \n";
    for (int i = 1; i <= arr_size; i++)
    {
        cout << i << ". ";
        cin >> temp_var;
        vec.emplace_back(temp_var);
    }

    Frequencyfunc(vec);
    
    return 0;
}

/* 
  =============================================================================
  REVISION NOTES: Highest & Lowest Frequency Element (LeetCode Frequency Pattern)
  =============================================================================

  1. DYNAMIC INITIALIZATION FOR MIN/MAX:
     - `pair<int, int> maxPr = *hash.begin();` safely sets your initial reference 
       point using an existing element in the map. Avoids arbitrary default 
       values like 0 or INT_MAX for frequency elements.

  2. SINGLE-PASS MAP ITERATION:
     - Finding min and max simultaneously reduces map iterations from 2 passes 
       to 1 pass, keeping time complexity strictly $O(U)$ where $U$ is unique elements.

  3. COMPLEXITY ANALYSIS:
     - Time Complexity  : $O(N)$ to build map + $O(U)$ to find min/max = $O(N)$ overall.
     - Space Complexity : $O(U)$ auxiliary space for $U$ unique elements in map.
  =============================================================================
*/