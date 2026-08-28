#include <iostream>
#include <map>
#include <iomanip>
using namespace std;
int main()
{
    map<string, double> storeInventory;
    storeInventory["Laptop"] = 850.50;
    storeInventory["Mouse"] = 25.00;
    storeInventory["Keyboard"] = 45.99;
    storeInventory["Monitor"] = 199.99;
    storeInventory["Mouse"] = 29.99;
    int i = 1;
    if (storeInventory.count("Headphones") == 0)
    {
        storeInventory["Headphones"] = 59.99;
    }
    cout << endl
         << endl
         << "    Item Name          Price" << endl;
    map<string, double>::iterator it;
    for (it = storeInventory.begin(); it != storeInventory.end(); it++)
    {
        cout << i << ". " << left << setw(20) << it->first << it->second << endl;
        i++;
    }
    cout << endl
         << endl;
    return 0;
}