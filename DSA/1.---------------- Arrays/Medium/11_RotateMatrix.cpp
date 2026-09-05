#include <iostream>
#include <vector>
using namespace std;
void rotate_1(vector<vector<int>>& matrix) {
    int m=matrix.size();    
    vector<int> vec,arr_vec;
    for(int i=0;i<m;i++)
     for(int j=0; j<m; j++)
      vec.emplace_back(matrix[i][j]);
    
    for (int i = m - 1; i >= 0; i--)
     for (int j = 0; j<m; j++)
     arr_vec.emplace_back(vec[vec.size()-j*m-i-1]);

    int k=0;
    for(int i=0;i<m;i++)
     for(int j=0; j<m; j++)
      {
        matrix[i][j]=arr_vec[k++];
      }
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