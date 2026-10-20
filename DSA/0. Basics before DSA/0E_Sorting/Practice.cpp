#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

//----------------------------------- SELECTION SORT --------------------------------------------------------
vector<int> SelectionSort(vector<int> arr)
{
    for(int i = 0; i < arr.size(); i++)
    {
        int minimum = i;
        for(int j = i + 1; j < arr.size(); j++)
        if(arr[j] < arr[minimum]) minimum = j;
        swap(arr[i], arr[minimum]);
    }
    return arr;
}

//----------------------------------- BUBBLE SORT --------------------------------------------------------
vector<int> BubbleSort(vector<int> arr)
{
    int n = arr.size();
    for(int i = n - 1; i >= 0; i--)
    {
        bool flag = 0;
        for(int j = 0; j < i; j++)
        if(arr[j] > arr[j + 1]) 
        {
            swap(arr[j], arr[j + 1]);
            flag = 1;
        }
        if(!flag) break;
    }
    return arr;
}

//----------------------------------- INSERTION SORT --------------------------------------------------------
vector<int> InsertionSort(vector<int> arr)
{
    int n = arr.size();
    for(int i = 1; i < n; i++)
    {
        int j = i, current = arr[j];
        while(j > 0 && arr[j - 1] > current)
        {
            arr[j] = arr[j - 1];
            j--;
        }
        if(arr[j] != current) arr[j] = current;
    }
    return arr;
}

//----------------------------------- MERGE SORT -----------------------------------------------------------
void Merge(vector<int> &arr, int low, int mid, int high)
{
    int i = low, j = mid + 1;
    vector<int> temp;
    while(i <= mid && j <= high)
    {
        while(i <= mid && arr[i] <= arr[j]) temp.push_back(arr[i++]);
        while(j <= high && arr[j] <= arr[i]) temp.push_back(arr[j++]);
    }
    while(i <= mid) temp.push_back(arr[i++]);
    while(j <= high) temp.push_back(arr[j++]);
    for(int i = 0; i < temp.size(); i++)
    {
        arr[low + i] = temp[i];
    }
}
void MergeSortHelper(vector<int> &arr, int low, int high)
{
    if(low == high) return;
    int mid = (low + high) / 2;
    MergeSortHelper(arr, low, mid);
    MergeSortHelper(arr, mid + 1, high);
    Merge(arr, low, mid, high);
}
vector<int> MergeSort(vector<int> arr)
{
    MergeSortHelper(arr, 0, arr.size() - 1);
    return arr;
}

//----------------------------------- QUICK SORT --------------------------------------------------------------


//----------------------------------- Main Function --------------------------------------------------------------
int main()
{
   vector<int> vec = {5, -3, 9, 0, 5, 2, -3, 8, 1, 9, 4, 7};
   vector<int> expected = {5, -3, 9, 0, 5, 2, -3, 8, 1, 9, 4, 7};
   sort(expected.begin(), expected.end());
   cout << (SelectionSort(vec) == expected ? "Selection Sort PASSED" : "Selection Sort FAILED") << endl;
   cout << (BubbleSort(vec) == expected ? "Bubble Sort PASSED" : "Bubble Sort FAILED") << endl;
   cout << (InsertionSort(vec) == expected ? "Insertion Sort PASSED" : "Insertion Sort FAILED") << endl;
   cout << (MergeSort(vec) == expected ? "Merge Sort PASSED" : "Merge Sort FAILED") << endl;

  return 0;
}