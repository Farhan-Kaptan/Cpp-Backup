#include <iostream>
#include <vector>
#include<utility>
#include<unordered_set>
using namespace std;
void setZeroes_1(vector<vector<int>>& matrix) {
        vector<pair<int,int>> vec_pairs;
        for(int i=0;i<matrix.size();i++)
         for(int j=0;j<matrix[i].size();j++)
          if(matrix[i][j]==0)  vec_pairs.push_back({i,j});
          
        for(int i=0;i<matrix.size();i++)
        {
            bool flag=0;
            for(auto it:vec_pairs)
             if(it.first==i) flag=1;
            if(flag)
            {
                for(int j=0;j<matrix[i].size();j++) matrix[i][j]=0;
                continue;
            }
            for(int j=0;j<matrix[i].size();j++)
            {
             bool flag=0;
             for(auto it:vec_pairs) if(it.second==j) flag=1;
             if(flag)
            matrix[i][j]=0;
              }
        }  
        
    }
 void setZeroes_2(vector<vector<int>>& matrix) {
        vector<vector<int>> copy_matrix=matrix;
        for(int i=0;i<copy_matrix.size();i++)
            for(int j=0;j<copy_matrix[i].size();j++)
                if(copy_matrix[i][j]==0)
                {
                    for(int k=0;k<copy_matrix[i].size();k++) matrix[i][k]=0;
                    for(int k=0;k<copy_matrix.size();k++)    matrix[k][j]=0;
                }
    }
void setZeroes_3(vector<vector<int>>& matrix) {
       unordered_set<int> zeroes_at_i, zeroes_at_j;
       for(int i=0;i<matrix.size();i++)
        for(int j=0;j<matrix[i].size();j++)
        {
         if(matrix[i][j]==0)
         {if(!zeroes_at_i.contains(i)) zeroes_at_i.insert(i);
         if(!zeroes_at_j.contains(j)) zeroes_at_j.insert(j);}
        }
       for(auto it:zeroes_at_i)
        for(int k=0;k<matrix[it].size();k++)
         matrix[it][k]=0;
       for(auto it:zeroes_at_j)
        for(int k=0;k<matrix.size();k++)
         matrix[k][it]=0;
    }
void setZeroes_3_1(vector<vector<int>>& matrix) {
       vector<int> arr_row(matrix.size()), arr_col(matrix[0].size());
       for(int i=0;i<matrix.size();i++)
        for(int j=0;j<matrix[i].size();j++)
         if(matrix[i][j]==0)
            arr_row[i]=1,arr_col[j]=1;
       for(int i=0;i<matrix.size();i++)
        for(int j=0;j<matrix[i].size();j++)  
         if(arr_row[i]==1 || arr_col[j]==1) matrix[i][j]=0;
    }
void setZeroes_4(vector<vector<int>>& matrix) {
       for(int i=0;i<matrix.size();i++)
        for(int j=0;j<matrix[i].size();j++)
         if(matrix[i][j]==0)
         {
            for(int k=0;k<matrix[i].size();k++)
             if(matrix[i][k]!=0) matrix[i][k]=INT_MIN+920;
            for(int l=0;l<matrix.size();l++)
             if(matrix[l][j]!=0) matrix[l][j]=INT_MIN+920;
         }
       for(int i=0;i<matrix.size();i++)
        for(int j=0;j<matrix[i].size();j++)
         if(matrix[i][j]==INT_MIN+920) matrix[i][j]=0;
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