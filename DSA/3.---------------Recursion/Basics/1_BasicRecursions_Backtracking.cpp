#include <iostream>
using namespace std;

void PrintingName(int n)
{
    if(n == 0) return;
    cout << "GTA VI" << endl;
    PrintingName(n - 1);
}

void Print1toN(int n, int i = 1)
{
    if(i == n + 1) return;
    cout << i << endl;
    Print1toN(n, i + 1);
}

void PrintNto1(int n)
{
    if(n == 0) return;
    cout << n << endl;
    PrintNto1(n - 1);
}

void Print1toN_backtracking(int n)
{
    if(n == 0) return;
    Print1toN_backtracking(n - 1);
    cout << n << endl;
}

void PrintNto1_backtracking(int n, int i = 1)
{
    if(i == n + 1) return;
    PrintNto1_backtracking(n, i + 1);
    cout << i << endl;
}
int main()
{
    int choice = 6, n;

    while(true)
    {
        cout << "Enter a choice from 1 to 5(enter 0 to exit): ";
        cin >> choice;
        if (choice == 0) return 0;
        cout << "Enter a number for recursion: ";
        cin >> n;
        switch (choice)
        {
            case 0:
                break;
            
            case 1:
                PrintingName(n);
                break;

            case 2:
                Print1toN(n);
                break;

            case 3:
                PrintNto1(n);
                break;

            case 4:
                Print1toN_backtracking(n);
                break;

            case 5:
                PrintNto1_backtracking(n);
                break;

            default:
                cout << "Invalid Choice." << endl;
                break;
        }
    }
    return 0;
}