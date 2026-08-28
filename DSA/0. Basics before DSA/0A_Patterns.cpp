#include <bits/stdc++.h>
using namespace std;
void pattern1(int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cout << "*";
        }
        cout << endl;
    }
}
void pattern2(int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j <= i; j++)
        {
            cout << "*";
        }
        cout << endl;
    }
}
void pattern3(int n)
{
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= i; j++)
        {
            cout << j;
        }
        cout << endl;
    }
}
void pattern4(int n)
{
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= i; j++)
        {
            cout << i;
        }
        cout << endl;
    }
}
void pattern5(int n)
{
    for (int i = n; i > 0; i--)
    {
        for (int j = 0; j < i; j++)
        {
            cout << "*";
        }
        cout << endl;
    }
}
void pattern6(int n)
{
    for (int i = n; i >= 1; i--)
    {
        for (int j = 1; j <= i; j++)
        {
            cout << j;
        }
        cout << endl;
    }
}
void pattern7(int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            cout << " ";
        }
        for (int j = 0; j < (2 * i + 1); j++)
        {
            cout << "*";
        }
        for (int j = 0; j < n - i - 1; j++)
        {
            cout << " ";
        }
        cout << endl;
    }
}
// void pattern8(int n)
// {
//     for (int i = n - 1; i >= 0; i--)
//     {
//         for (int j = 0; j < n - i - 1; j++)
//         {
//             cout << " ";
//         }
//         for (int j = 0; j < (2 * i + 1); j++)
//         {
//             cout << "*";
//         }
//         for (int j = 0; j < n - i - 1; j++)
//         {
//             cout << " ";
//         }
//         cout << endl;
//     }
// }
void pattern8(int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < i; j++)
        {
            cout << " ";
        }
        for (int j = 0; j < (2 * (n - i)) - 1; j++)
        {
            cout << "*";
        }
        for (int j = 0; j < i; j++)
        {
            cout << " ";
        }
        cout << endl;
    }
}
void pattern9(int n)
{
    pattern7(n);
    pattern8(n);
}
void pattern10(int n)
{
    int stars;
    for (int i = 1; i <= (2 * n - 1); i++)
    {
        if (i < n)
            stars = i;
        else
            stars = (2 * n - i);
        for (int j = 0; j < stars; j++)
        {
            cout << "*";
        }
        cout << endl;
    }
}
void pattern11(int n)
{
    for (int i = 0; i < n; i++)
    {
        bool flag;
        if (i % 2 == 0)
            flag = 1;
        else
            flag = 0;
        for (int j = 0; j <= i; j++)
        {
            cout << flag << " ";
            if (flag == 0)
                flag = 1;
            else
                flag = 0;
        }
        cout << endl;
    }
}
void pattern12(int n)
{
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= i; j++)
        {
            cout << j;
        }
        for (int j = 1; j <= 2 * (n - i); j++)
        {
            cout << " ";
        }
        for (int j = i; j >= 1; j--)
        {
            cout << j;
        }
        cout << endl;
    }
}
void pattern13(int n)
{
    int count = 1;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j <= i; j++)
        {
            cout << count++ << " ";
        }
        cout << endl;
    }
}
void pattern14(int n)
{
    for (int i = 0; i < n; i++)
    {
        for (char l = 'A'; l <= 'A' + i; l++)
        {
            cout << l;
        }
        cout << endl;
    }
}
void pattern15(int n)
{
    for (int i = 1; i <= n; i++)
    {
        for (char l = 'A'; l <= 'A' + n - i; l++)
        {
            cout << l;
        }
        cout << endl;
    }
}
void pattern16(int n)
{
    for (int i = 0; i < n; i++)
    {
        char l = 'A' + i;
        for (int j = 0; j <= i; j++)
        {
            cout << l;
        }
        cout << endl;
    }
}
void pattern17(int n)
{
    for (int i = 0; i < n; i++)
    {
        char l = 'A';
        for (int j = 1; j < n - i; j++)
        {
            cout << " ";
        }
        for (int j = 0; j < (2 * i + 1); j++)
        {
            cout << l;
            if (j < i)
                l = l + 1;
            else
                l = l - 1;
        }
        for (int j = 1; j < n - i; j++)
        {
            cout << " ";
        }
        cout << endl;
    }
}
void pattern18(int n)
{
    for (int i = 1; i <= n; i++)
    {
        for (int j = i; j >= 1; j--)
        {
            char l = 'A' + n - j;
            cout << l;
        }
        cout << endl;
    }
}
void pattern19(int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n - i; j++)
        {
            cout << "*";
        }
        for (int j = 0; j < i; j++)
        {
            cout << "  ";
        }
        for (int j = 0; j < n - i; j++)
        {
            cout << "*";
        }
        cout << endl;
    }
    for (int i = n - 1; i >= 0; i--)
    {
        for (int j = 0; j < n - i; j++)
        {
            cout << "*";
        }
        for (int j = 0; j < i; j++)
        {
            cout << "  ";
        }
        for (int j = 0; j < n - i; j++)
        {
            cout << "*";
        }
        cout << endl;
    }
}
void pattern20(int n)
{
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= i; j++)
        {
            cout << "*";
        }
        for (int j = 0; j < n - i; j++)
        {
            cout << "  ";
        }
        for (int j = 1; j <= i; j++)
        {
            cout << "*";
        }
        cout << endl;
    }
    for (int i = n - 1; i >= 1; i--)
    {
        for (int j = 1; j <= i; j++)
        {
            cout << "*";
        }
        for (int j = 0; j < n - i; j++)
        {
            cout << "  ";
        }
        for (int j = 1; j <= i; j++)
        {
            cout << "*";
        }
        cout << endl;
    }
}
void pattern21(int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << "*";
    }
    cout << endl;
    for (int i = 0; i < n - 2; i++)
    {
        cout << "*";
        for (int j = 0; j < n - 2; j++)
        {
            cout << " ";
        }
        cout << "*";
        cout << endl;
    }
    for (int i = 0; i < n; i++)
    {
        cout << "*";
    }
}
void pattern22(int n)
{
    for (int i = 0; i < 2 * n - 1; i++)
    {
        for (int j = 0; j < 2 * n - 1; j++)
        {
            int top = i;
            int left = j;
            int bottom = 2 * n - 2 - i;
            int right = 2 * n - 2 - j;
            cout <<n-min(min(top, left), min(bottom, right));
        }
        cout << endl;
    }
}
int main()
{
    int n, p;
    cout << "Enter the Pattern Number 1 to 22 : ";
    cin >> p;
    cout << "Enter any number : ";
    cin >> n;
    switch (p)
    {
    case 1:
    {
        pattern1(n);
        break;
    }
    case 2:
    {
        pattern2(n);
        break;
    }
    case 3:
    {
        pattern3(n);
        break;
    }
    case 4:
    {
        pattern4(n);
        break;
    }
    case 5:
    {
        pattern5(n);
        break;
    }
    case 6:
    {
        pattern6(n);
        break;
    }
    case 7:
    {
        pattern7(n);
        break;
    }
    case 8:
    {
        pattern8(n);
        break;
    }
    case 9:
    {
        pattern9(n);
        break;
    }
    case 10:
    {
        pattern10(n);
        break;
    }
    case 11:
    {
        pattern11(n);
        break;
    }
    case 12:
    {
        pattern12(n);
        break;
    }
    case 13:
    {
        pattern13(n);
        break;
    }
    case 14:
    {
        pattern14(n);
        break;
    }
    case 15:
    {
        pattern15(n);
        break;
    }
    case 16:
    {
        pattern16(n);
        break;
    }
    case 17:
    {
        pattern17(n);
        break;
    }
    case 18:
    {
        pattern18(n);
        break;
    }
    case 19:
    {
        pattern19(n);
        break;
    }
    case 20:
    {
        pattern20(n);
        break;
    }
    case 21:
    {
        pattern21(n);
        break;
    }
    case 22:
    {
        pattern22(n);
        break;
    }

    default:
        cout << "Enter valid Pattern Number.";
    }
    return 0;
}