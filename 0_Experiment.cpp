#include <iostream>
#include <vector>
using namespace std;

int main()
{
  int m_size = 3;
  vector<int> vec = {1, 2, 3, 4, 5, 6, 7, 8, 9},arr_vec;
  for (int i = m_size - 1; i >= 0; i--)
    for (int j = 0; j<m_size; j++)
     arr_vec.emplace_back(vec[vec.size()-j*m_size-i-1]);
  for(int i:arr_vec)
   cout<<i<<" ";
      return 0;
}