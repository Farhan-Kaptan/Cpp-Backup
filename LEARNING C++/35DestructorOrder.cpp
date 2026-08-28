#include <iostream>
using namespace std;
class simpleConnection
{
public:
    simpleConnection()
    {
        cout << "1. Base Connection established." << endl;
    }
    ~simpleConnection()
    {
        cout << "4. Base Connection closed from memory.";
    }
};
class secureMemory : public simpleConnection
{
public:
    secureMemory()
    {
        cout << "2. Derived Secure layer initialized." << endl;
    }
    ~secureMemory()
    {
        cout << "3. Derived Secure layer torn down." << endl;
    }
};
int main()
{
    cout << "--- Opening Scope Block ---" << endl;
    {
        secureMemory conn;
        cout << endl << "--- Inside Scope Block ---" << endl;
    } // Object goes out of scope here! Watch the destructor text numbers fire out.

    cout << endl << "--- Scope Block Closed ---" << endl;
    return 0;
}