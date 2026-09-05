// Solves Spiral Matrix Traversal using User Index Management (Historical Attempt) and Standard Optimal 4-Boundary Pointers.
#include <iostream>
#include <vector>
using namespace std;
// 2 one is best 
// 1. USER ATTEMPT: Index & Count Management (Manual Shrinking)
// Time Complexity: O(N * M) | Space Complexity: O(1) auxiliary space (excluding result vector)
vector<int> spiralOrder_1_UserApproach_ManualIndex(vector<vector<int>>& matrix) {
        vector<int> ans_vec;
        int row=matrix.size(), column=matrix[0].size();
        if(row==1) return matrix[0];
        if(column==1) 
        {for(int i=0;i<row;i++)
         ans_vec.push_back(matrix[i][0]);
        return ans_vec;}
        //if(row==1 && column==1) return matrix;
        int count=0;
        int i=0, j=0;
        while(i<row && j<column){
        while(j<column)
            ans_vec.push_back(matrix[i][j++]);
        j--;
        i++;
        if(i>=row) break;
        while(i<row)
         ans_vec.push_back(matrix[i++][j]);
        i--;
        j--;
        if(j<count) break;
        while(j>=count)
            ans_vec.push_back(matrix[i][j--]);
        j++;
        i--;
        while(i>count)
            ans_vec.push_back(matrix[i--][j]);
        i++;
        count++;
        i=count , j=count;
        row--;
        column--;
    }
    return ans_vec;
    }

// 2. STANDARD OPTIMAL APPROACH: 4-Boundary Pointers (Top, Bottom, Left, Right)
// Time Complexity: O(N * M) | Space Complexity: O(1) auxiliary space (excluding result vector)
vector<int> spiralOrder_2_StandardOptimal_BoundaryPointers(vector<vector<int>>& matrix) {
        vector<int> ans_vec;
        int left = 0, right = matrix[0].size()-1;
        int top = 0, bottom = matrix.size()-1;
        while(left <= right && top <= bottom)
        {
            // 1. Traverse Left -> Right along 'top' row
            for(int i = left; i <= right; i++) 
              ans_vec.push_back(matrix[top][i]);
            top++;

            // 2. Traverse Top -> Bottom down 'right' column
            for(int i = top; i <= bottom; i++)
              ans_vec.push_back(matrix[i][right]);
            right--;

            // 3. Traverse Right -> Left along 'bottom' row
            if(top <= bottom)
            {
             for(int i = right; i >= left; i--)
              ans_vec.push_back(matrix[bottom][i]);
            bottom--;
            }

            // 4. Traverse Bottom -> Top up 'left' column
            if(left <= right)
            {
             for(int i = bottom; i>=top; i--)
              ans_vec.push_back(matrix[i][left]);
            left++;   
            }          
        }
        return ans_vec;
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
  SPIRAL MATRIX TRAVERSAL: COMPLEXITY & REVISION NOTES
  =============================================================================

  1. THE 4-BOUNDARY POINTER PATTERN:
     - Boundary Variables: `top = 0`, `bottom = N - 1`, `left = 0`, `right = M - 1`[cite: 4].
     - Core Loop Condition: `while(left <= right && top <= bottom)`[cite: 4].

  2. THE 4-STEP LAYERED MOVES:
     - Move 1 (Left  -> Right): Loop `i = left` to `right` at `matrix[top][i]`. Increment `top++`[cite: 4].
     - Move 2 (Top   -> Bottom): Loop `i = top` to `bottom` at `matrix[i][right]`. Decrement `right--`[cite: 4].
     - Move 3 (Right -> Left) : Check `if(top <= bottom)`. Loop `i = right` to `left` at `matrix[bottom][i]`. Decrement `bottom--`[cite: 4].
     - Move 4 (Bottom -> Top) : Check `if(left <= right)`. Loop `i = bottom` to `top` at `matrix[i][left]`. Increment `left++`[cite: 4].

  3. CRITICAL EDGE CASE GUARDS:
     - Why `if(top <= bottom)` is required for Move 3: Prevents re-reading the same row in single-row matrices (e.g., $1 \times 4$) after `top++` runs in Move 1[cite: 4].
     - Why `if(left <= right)` is required for Move 4: Prevents re-reading the same column in single-column matrices (e.g., $4 \times 1$) after `right--` runs in Move 2[cite: 4].

  4. COMPLEXITY:
     - Time Complexity : O(N * M) -> Every element in the $N \times M$ matrix is processed exactly once[cite: 4].
     - Space Complexity: O(1) auxiliary space (excluding space used for the output `ans_vec`)[cite: 4].
  =============================================================================
*/