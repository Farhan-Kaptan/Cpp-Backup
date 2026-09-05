// Solves Set Matrix Zeroes using Brute Force Sentinel, Matrix Copy, Pair Storing, Hash Set / Array Tracking, and Standard In-Place Marking.
#include <iostream>
#include <vector>
#include <utility>
#include <unordered_set>
#include <climits>
using namespace std;

// 1. ABSOLUTE BRUTE FORCE APPROACH: Sentinel Value Substitution (INT_MIN + 920)
// Time Complexity: O((N*M) * (N+M)) | Space Complexity: O(1) auxiliary space
void setZeroes_1_BruteForce_Sentinel(vector<vector<int>>& matrix) {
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

// 2. BETTER APPROACH (Matrix Copy): Deep copy original matrix to reference initial zeros
// Time Complexity: O(N*M * (N+M)) | Space Complexity: O(N*M) auxiliary space
void setZeroes_2_MatrixCopy(vector<vector<int>>& matrix) {
        vector<vector<int>> copy_matrix=matrix;
        for(int i=0;i<copy_matrix.size();i++)
            for(int j=0;j<copy_matrix[i].size();j++)
                if(copy_matrix[i][j]==0)
                {
                    for(int k=0;k<copy_matrix[i].size();k++) matrix[i][k]=0;
                    for(int k=0;k<copy_matrix.size();k++)    matrix[k][j]=0;
                }
    }

// 3. USER APPROACH: Vector of Pairs (Coordinates Storage)
// Time Complexity: O(N*M * K) where K is zero count | Space Complexity: O(K) auxiliary space
void setZeroes_3_UserApproach_VectorPairs(vector<vector<int>>& matrix) {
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

// 4. BETTER APPROACH: Unordered Sets (Row/Col Hash Sets)
// Time Complexity: O(N*M) average | Space Complexity: O(N + M) auxiliary space
void setZeroes_4_HashSet(vector<vector<int>>& matrix) {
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

// 5. BETTER APPROACH: Hash Arrays (Marker Vectors)
// Time Complexity: O(N*M) | Space Complexity: O(N + M) auxiliary space
void setZeroes_5_HashArrays(vector<vector<int>>& matrix) {
       vector<int> arr_row(matrix.size()), arr_col(matrix[0].size());
       for(int i=0;i<matrix.size();i++)
        for(int j=0;j<matrix[i].size();j++)
         if(matrix[i][j]==0)
            arr_row[i]=1,arr_col[j]=1;
       for(int i=0;i<matrix.size();i++)
        for(int j=0;j<matrix[i].size();j++)  
         if(arr_row[i]==1 || arr_col[j]==1) matrix[i][j]=0;
    }

// 6. STANDARD OPTIMAL APPROACH: In-Place Using 1st Row and 1st Column as Markers
// Time Complexity: O(N*M) | Space Complexity: O(1) auxiliary space
void setZeroes_6_StandardOptimal_InPlace(vector<vector<int>>& matrix) {
    int n = matrix.size();
    int m = matrix[0].size();
    int col0 = 1; // Extra flag for column 0 state

    // Pass 1: Use 1st row and 1st column as tracking markers
    for (int i = 0; i < n; i++) {
        if (matrix[i][0] == 0) col0 = 0;
        for (int j = 1; j < m; j++) {
            if (matrix[i][j] == 0) {
                matrix[i][0] = 0;
                matrix[0][j] = 0;
            }
        }
    }

    // Pass 2: Fill inner matrix using row/col markers
    for (int i = 1; i < n; i++) {
        for (int j = 1; j < m; j++) {
            if (matrix[i][0] == 0 || matrix[0][j] == 0) {
                matrix[i][j] = 0;
            }
        }
    }

    // Pass 3: Process 1st row marker
    if (matrix[0][0] == 0) {
        for (int j = 0; j < m; j++) matrix[0][j] = 0;
    }

    // Pass 4: Process 1st column marker using col0 flag
    if (col0 == 0) {
        for (int i = 0; i < n; i++) matrix[i][0] = 0;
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

/* 
  =============================================================================
  SET MATRIX ZEROES: COMPLEXITY & QUICK REVISION NOTES
  =============================================================================

  1. ABSOLUTE BRUTE FORCE APPROACH (Sentinel Value):
     - Idea            : When `0` is found, set non-zero row/col elements to a dummy sentinel (`INT_MIN + 920`). Convert sentinels to `0` in Pass 2[cite: 6].
     - Time Complexity : O((N*M) * (N+M))[cite: 6]
     - Space Complexity: O(1) auxiliary space[cite: 6]

  2. BETTER APPROACH (Hash Arrays / Hash Sets):
     - Idea            : Use row and col arrays (`arr_row[N]`, `arr_col[M]`) or `unordered_set` to mark zero rows/cols[cite: 6].
     - Time Complexity : O(N*M)[cite: 6]
     - Space Complexity: O(N + M) auxiliary space[cite: 6]

  3. USER APPROACH (Vector of Pairs):
     - Idea            : Store coordinates `{i, j}` of zeros in a vector, then re-scan pairs for every row/col index[cite: 6].
     - Time Complexity : O(N*M * K) where K is total zeros[cite: 6].
     - Space Complexity: O(K) auxiliary space[cite: 6].

  4. STANDARD OPTIMAL APPROACH (In-Place Row 0 & Col 0 Markers):
     - Key Insight     : Instead of creating extra arrays `arr_row[N]` and `arr_col[M]`, use `matrix[i][0]` and `matrix[0][j]` as in-place markers.
     - Collision Check : `matrix[0][0]` overlaps for both row 0 and col 0. Resolve by using a separate variable `col0` for column 0.
     - Traversal Order : Traverse inner matrix `(1..n-1, 1..m-1)` FIRST before applying updates to row 0 and col 0 markers to avoid corrupting data mid-pass.
     - Time Complexity : O(N*M)
     - Space Complexity: O(1) auxiliary space
  =============================================================================
*/