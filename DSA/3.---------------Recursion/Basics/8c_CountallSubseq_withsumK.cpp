#include <iostream>
#include <vector>
using namespace std;
int Count_Subsequences(vector<int> &arr, vector<int> &ls, int k,int i = 0, int sum = 0)
{
    if(i >= arr.size()) 
    {
        if(sum == k) return 1;
        return 0;
    }
    int cnt = 0;
    ls.push_back(arr[i]);
    cnt += Count_Subsequences(arr, ls, k, i + 1, sum + arr[i]);
    ls.pop_back();
    cnt += Count_Subsequences(arr, ls, k, i + 1, sum);
    return cnt;
}
int Count_Subsequences_Clean(const vector<int>& arr, int k, int i = 0, int sum = 0) {
    // Note: Add `if (sum > k) return 0;` ONLY if constraints guarantee all arr[i] > 0
    if (i >= arr.size()) {
        return (sum == k) ? 1 : 0;
    }

    int left = Count_Subsequences_Clean(arr, k, i + 1, sum + arr[i]); // Pick
    int right = Count_Subsequences_Clean(arr, k, i + 1, sum);         // Not-Pick

    return left + right;
}
int main() {
    int n;
    cout << "Enter the size of array: ";
    cin >> n;

    vector<int> arr;
    int temp;
    cout << "Enter the elements of array: ";
    for(int i = 0; i < n; i++)
    {
        cin >> temp;
        arr.push_back(temp);
    }

    int k;
    cout << "Enter the sum of subsequence:";
    cin >> k;

    vector<int> ls;
    cout << "There are " << Count_Subsequences(arr, ls, k) << " Subsequences with sum " << k;
return 0;
}