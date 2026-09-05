// Solves Rotate Image (Rotate Matrix by 90 Degrees Clockwise) using 1D Vector Indexing, Matrix Copy, In-Place Transpose with Two-Pointers, and In-Place Transpose with std::reverse.
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// 1. ABSOLUTE BRUTE FORCE APPROACH: Flatten Matrix into 1D Vector & Re-index
// Time Complexity: O(N^2) | Space Complexity: O(N^2) auxiliary space
void rotate_1_BruteForce_1DVector(vector<vector<int>>& matrix) {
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

// 2. BETTER BRUTE FORCE APPROACH: Matrix Copy & Coordinate Mapping [matrix[j][N-1-i] = copy[i][j]]
// Time Complexity: O(N^2) | Space Complexity: O(N^2) auxiliary space
void rotate_2_MatrixCopy(vector<vector<int>>& matrix) {
    vector<vector<int>> copy_matrix=matrix;
    int len_matrix=matrix.size();
    for(int i=0; i<len_matrix; i++)
     for(int j=0; j<len_matrix; j++)
      matrix[j][len_matrix-1-i]=copy_matrix[i][j];
}

// 3. OPTIMAL IN-PLACE APPROACH 1: Transpose Matrix + Manual Two-Pointer Row Reverse
// Time Complexity: O(N^2) | Space Complexity: O(1) auxiliary space
void rotate_3_Optimal_Transpose_TwoPointers(vector<vector<int>>& matrix) {
    int n=matrix.size();
    for(int i=0; i<n; i++)
     for(int j=i+1; j<n; j++)
       swap(matrix[i][j],matrix[j][i]);
    int left=0, right=n-1;
    while(left<right)
    {
        for(int i=0; i<n; i++)
         swap(matrix[i][left],matrix[i][right]);
        left++;
        right--;
    }
}

// 4. OPTIMAL IN-PLACE APPROACH 2: Transpose Matrix + std::reverse
// Time Complexity: O(N^2) | Space Complexity: O(1) auxiliary space
void rotate_4_Optimal_Transpose_STLReverse(vector<vector<int>>& matrix) {
    int n=matrix.size();
    for(int i=0; i<n; i++)
     for(int j=i+1; j<n; j++)
       swap(matrix[i][j],matrix[j][i]);
    for(int i=0; i<n; i++)
     reverse(matrix[i].begin(),matrix[i].end());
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
  ROTATE MATRIX BY 90 DEGREES CLOCKWISE: COMPLEXITY & REVISION NOTES
  =============================================================================

  1. BRUTE FORCE APPROACH (1D Flattened Vector Indexing):
     - Idea            : Flatten $N \times N$ matrix into a single 1D array of size $N^2$[cite: 6]. Apply mathematical coordinate conversion `vec[vec.size() - j*N - i - 1]` to map rotated indices back[cite: 6].
     - Time Complexity : $O(N^2)$ (3 linear passes)[cite: 6]
     - Space Complexity: $O(N^2)$ auxiliary space[cite: 6]

  2. BETTER APPROACH (Matrix Copy & Index Mapping):
     - Core Formula    : Element at `matrix[i][j]` moves to position `[j][N - 1 - i]` in the rotated matrix[cite: 6].
     - Implementation  : Create an $N \times N$ deep copy of the original matrix[cite: 6]. Fill original matrix using `matrix[j][N - 1 - i] = copy_matrix[i][j]`[cite: 6].
     - Time Complexity : $O(N^2)$[cite: 6]
     - Space Complexity: $O(N^2)$ auxiliary space[cite: 6]

  3. STANDARD OPTIMAL APPROACH (In-Place Transpose + Reverse):
     - Key Pattern     : Rotating a matrix by 90° Clockwise is equivalent to:
                         Step 1: **Transpose** the matrix (Swap `matrix[i][j]` with `matrix[j][i]` for $j > i$)[cite: 6].
                         Step 2: **Reverse each row** (Using two pointers or `std::reverse`)[cite: 6].
     - Transpose Bounds: Upper triangle loop bounds `for(j = i + 1; j < N; j++)` prevents swapping elements twice back to their original position[cite: 6].
     - Variant Note    : For 90° **Counter-Clockwise** rotation: Transpose first, then **Reverse each column** (or reverse rows first, then transpose).
     - Time Complexity : $O(N^2)$ ($O(N^2/2)$ for transpose + $O(N^2/2)$ for reverse)[cite: 6]
     - Space Complexity: $O(1)$ auxiliary space (In-Place modification)[cite: 6]
  =============================================================================
*/