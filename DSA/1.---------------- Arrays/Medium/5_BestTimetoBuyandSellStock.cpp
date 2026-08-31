// Solves Best Time to Buy and Sell Stock using Brute Force, Two Pointers, and Optimal Min Cost tracking.
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// 1. BRUTE FORCE APPROACH: Check all buy/sell pairs (i, j) where j > i
// Time Complexity: O(N^2) | Space Complexity: O(1)
int maxProfit_1_BruteForce(vector<int>& prices) {
    int max_profit=0;
    for(int i=0;i<prices.size();i++)
     for(int j=i+1;j<prices.size();j++)
     {
        max_profit=max(max_profit,prices[j]-prices[i]); // Check potential profit
     }
    return max_profit;
    }

// 2. BETTER APPROACH: Two Pointers (Sliding Window)
// Time Complexity: O(N) | Space Complexity: O(1)
int maxProfit_2_TwoPointers(vector<int>& prices) {
    int i=0,j=1;
    int max_profit=0;
    while(j<prices.size())
    {
        if(prices[j]<prices[i]) i=j; // Shift buy pointer if a lower price is found
        else max_profit=max(max_profit,prices[j]-prices[i]);
        j++;
    }
    return max_profit;
    }

// 3. OPTIMAL APPROACH: Dynamic Minimum Cost Tracking
// Time Complexity: O(N) | Space Complexity: O(1)
int maxProfit_3_Optimal(vector<int>& prices) {
    int max_profit=0;
    int mini_cost=prices[0];
    for(int i=1;i<prices.size();i++)
    {
        max_profit=max(max_profit,prices[i]-mini_cost); // Calculate profit with minimum cost seen so far
        mini_cost=min(mini_cost,prices[i]);             // Update minimum buying price
    }
    return max_profit;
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

   int profit = maxProfit_3_Optimal(vec);
   cout<<"Maximum Profit : "<<profit<<endl;

   return 0;
}

/* 
  =============================================================================
  BEST TIME TO BUY AND SELL STOCK: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. BRUTE FORCE APPROACH (Nested Loops):
     - Idea            : Calculate profit for every possible buy day `i` and sell day `j` (where `j > i`).
     - Time Complexity : O(N^2)
     - Space Complexity: O(1)

  2. BETTER APPROACH (Two Pointers):
     - Idea            : Maintain buy pointer `i` and sell pointer `j`. If `prices[j] < prices[i]`, move buy pointer to `j` since a cheaper buy date was found.
     - Time Complexity : O(N) (Single pass)
     - Space Complexity: O(1)

  3. OPTIMAL APPROACH (Minimum Price Tracking):
     - Idea            : Iterate through prices while tracking `mini_cost` seen so far. Potential profit on day `i` is `prices[i] - mini_cost`.
     - Time Complexity : O(N) (Single pass)
     - Space Complexity: O(1) auxiliary space
  =============================================================================
*/