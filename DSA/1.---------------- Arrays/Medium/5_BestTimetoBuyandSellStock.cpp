#include <iostream>
#include <vector>
using namespace std;
int maxProfit_1(vector<int>& prices) {
    int max_profit=0;
    for(int i=0;i<prices.size();i++)
     for(int j=i+1;j<prices.size();j++)
     {
        max_profit=max(max_profit,prices[j]-prices[i]);
     }
    return max_profit;
    }
 int maxProfit_2(vector<int>& prices) {
    int i=0,j=1;
    int max_profit=0;
    while(j<prices.size())
    {
        if(prices[j]<prices[i]) i=j;
        else max_profit=max(max_profit,prices[j]-prices[i]);
        j++;
    }
    return max_profit;
    }
int maxProfit(vector<int>& prices) {
    int max_profit=0;
    int mini_cost=prices[0];
    for(int i=1;i<prices.size();i++)
    {
        max_profit=max(max_profit,prices[i]-mini_cost);
        mini_cost=min(mini_cost,prices[i]);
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


return 0;
}