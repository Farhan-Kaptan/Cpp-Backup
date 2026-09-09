#include <iostream>
#include <vector>
using namespace std;
vector<vector<int>> generate(int numRows) {
       vector<vector<int>> pascal_triangle(numRows);
       for(int i = 0; i < numRows; i++)
        for(int j = 0; j <= i; j++)
        {
           if(j == 0 || j == i)
            pascal_triangle[i].push_back(1);
           else
            pascal_triangle[i].push_back(pascal_triangle[i - 1][j - 1] + pascal_triangle[i - 1][j]);
        }
   return pascal_triangle;
   }
int pascalTriangleI(int r, int c) {
        int num = 1, den = 1;
        for(int i = 1; i <= c - 1; i++)
        {
            num *= r - i;
            den *= i;
        }
        return num / den;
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