#include <iostream>
#include <vector>
using namespace std;

void Print_subarr(vector<int> &arr, vector<int> ls, int k, bool &flag, int i = 0, int sum = 0)
{
    if(flag) return;
    if(i >= arr.size())
    {
        if(sum == k) 
        {
            flag = true;
            for(int j = 0; j < ls.size(); j++) 
                cout << ls[j] << " ";
            cout << endl;
        }
        return;
    }
    sum += arr[i];
    ls.push_back(arr[i]);
    Print_subarr(arr, ls, k, flag,  i + 1, sum);
    sum -= arr[i];
    ls.pop_back();
    Print_subarr(arr, ls, k ,flag,  i + 1, sum);
}

bool printOne_BoolReturn(const vector<int>& arr, vector<int>& ls, int k, int i = 0, int sum = 0) {
    if (i >= arr.size()) {
        if (sum == k) {
            for (int val : ls) cout << val << " ";
            cout << "\n";
            return true;
        }
        return false;
    }

    // Pick
    ls.push_back(arr[i]);
    if (printOne_BoolReturn(arr, ls, k, i + 1, sum + arr[i])) return true;

    // Backtrack & Not-Pick
    ls.pop_back();
    if (printOne_BoolReturn(arr, ls, k, i + 1, sum)) return true;

    return false;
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

    bool flag = false;
    Print_subarr(arr, {}, k, flag);
return 0;
}