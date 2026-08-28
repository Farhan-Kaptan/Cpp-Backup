#include <iostream>
using namespace std;
class sensorB;
class sensorA
{
    int secretcodeA;

public:
    void setCode(int code)
    {
        secretcodeA = code;
    }
    friend void compareSecrets(sensorA a, sensorB b);
};
class sensorB
{
    int secretcodeB;

public:
    void setCode(int code)
    {
        secretcodeB = code;
    }
    friend void compareSecrets(sensorA a, sensorB b);
};
void compareSecrets(sensorA a, sensorB b)
{
    cout << a.secretcodeA << endl;
    cout << b.secretcodeB << endl;
    if (a.secretcodeA > b.secretcodeB)
        cout << a.secretcodeA << " is larger.";
    else
        cout << b.secretcodeB << " is larger.";
}
int main()
{
    sensorA p;
    sensorB q;
    p.setCode(50);
    q.setCode(49);
    compareSecrets(p,q);
    return 0;
}