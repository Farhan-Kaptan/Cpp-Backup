#include <iostream>
using namespace std;
class dataVaultB;
class dataVaultA
{
    int valueA;

public:
    void setValue(int val)
    {
        valueA = val;
    }
    void display()
    {
        cout << valueA << endl;
    }
    friend void swapData(dataVaultA &x, dataVaultB &y);
};
class dataVaultB
{
    int valueB;

public:
    void setValue(int val)
    {
        valueB = val;
    }
    void display()
    {
        cout << valueB << endl;
    }
    friend void swapData(dataVaultA &x, dataVaultB &y);
};
void swapData(dataVaultA &x, dataVaultB &y)
{
    int temp = x.valueA;
    x.valueA = y.valueB;
    y.valueB = temp;
}
int main()
{
    dataVaultA a;
    dataVaultB b;
    a.setValue(50);
    b.setValue(100);
    a.display();
    b.display();
    swapData(a, b);
    a.display();
    b.display();
    return 0;
}
