#include <iostream>
#include <vector>
using namespace std;

void Print_subarr(vector<int> &arr, vector<int> ls, int k, int i = 0, int sum = 0)
{
    if(i >= arr.size())
    {
        if(sum == k) 
        {
            for(int j = 0; j < ls.size(); j++) 
                cout << ls[j] << " ";
            cout << endl;
        }
        return;
    }
    sum += arr[i];
    ls.push_back(arr[i]);
    Print_subarr(arr, ls, k, i + 1, sum);
    sum -= arr[i];
    ls.pop_back();
    Print_subarr(arr, ls, k , i + 1, sum);
}
int main() {
    int n;
    cout << "Enter the length of array:";
    cin >> n;
    
    vector<int> arr;
    int temp;
    cout << "Enter the elements of array:";
    for(int i = 0; i < n; i++) cin >> temp, arr.push_back(temp);

    int k;
    cout << "Enter the sum you want from subsequence: ";
    cin >> k;

    cout << "Subsequences with sum " << k << ":" << endl;

    Print_subarr(arr, {}, k);
return 0;
}