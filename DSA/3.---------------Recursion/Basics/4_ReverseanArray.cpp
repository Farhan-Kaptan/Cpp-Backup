#include <iostream>
using namespace std;

void reverse_func(int arr[],int n, int i = 0)
{
    if(i >= n / 2) return;
    swap(arr[i], arr[n - i - 1]);
    reverse_func(arr, n, i +1);
    
}
int main() {
    int len;
    cout << "Enter the size of array: "; 
    cin >> len;

    int arr[len];
    cout << "Enter the elements of array: ";
    for(int i = 0; i < len; i++) cin >> arr[i];
    
    reverse_func(arr, len);
    
    cout << "Reversed Array: ";
    for(int i = 0; i < len; i++) cout << arr[i] << " ";

      
return 0;
}