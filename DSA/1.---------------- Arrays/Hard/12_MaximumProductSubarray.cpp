#include <iostream>
#include <vector>
using namespace std;
int maxProduct(vector<int>& nums) {
        int n = nums.size();
        int max_product = INT_MIN;
        for(int i = 0; i < n; i++)
        {
            for(int j = i; j < n; j++)
            {
                int product = 1;
                for(int k = i; k <= j; k++) product *= nums[k];
                max_product = max(max_product, product);
            }
        }
        return max_product;
    }
int maxProduct(vector<int>& nums) {
        int n = nums.size();
        int max_product = INT_MIN;
        for(int i = 0; i < n; i++)
        {
            int product = 1;
            for(int j = i; j < n; j++)
            {
                product *= nums[j];
                max_product = max(max_product, product);
            }
        }
        return max_product;
    }
int maxProduct(vector<int>& nums) {
        int n = nums.size();
        int max_product = INT_MIN;
        int prefix = 1, suffix = 1;
        for(int i = 0; i < n; i++)
        {
            prefix *= nums[i];
            suffix *= nums[n - i -1];
            max_product = max(max_product, max(prefix, suffix));
            if(prefix == 0) prefix = 1;
            if(suffix == 0) suffix = 1;
        }
        return max_product;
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