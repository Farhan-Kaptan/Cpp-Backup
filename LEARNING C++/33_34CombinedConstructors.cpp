#include <iostream>
using namespace std;
class FixedDeposit
{
    long int principal;
    int years;
    float interestRate;
    float returnAmount;

public:
    FixedDeposit() {}
    FixedDeposit(long int p, int y, float r)
    {
        principal = p;
        years = y;
        interestRate = r;
        returnAmount = principal;
        for (int i = 0; i < y; i++)
        {
            returnAmount = returnAmount * (1 + interestRate);
        }
    }
    FixedDeposit(long int p, int y, int r)
    {
        principal = p;
        years = y;
        interestRate = r / 100;
        returnAmount = principal;
        for (int i = 0; i < y; i++)
        {
            returnAmount = returnAmount * (1 + interestRate);
        }
    }
    FixedDeposit(FixedDeposit &o)
    {
        principal = o.principal;
        years = o.years;
        interestRate = o.interestRate;
        returnAmount = o.returnAmount;
        cout << "ALERT: Copy Constructor Invoked! Cloning deposit record safely..."<<endl;
    }
    void showvalue()
    {
        cout << "Principal : " << principal << endl;
        cout << "Years : " << years << endl;
        cout << "Interest Rate : " << interestRate << endl;
        cout << "Return amount : " << returnAmount << endl;
    }
};
int main()
{
    int y;
    long int p;
    float r;
    FixedDeposit a;
    cout << "Enter Principal, Years and interest Rate:";
    cin >> p>>y>>r;
    a=FixedDeposit(p,y,r);
    a.showvalue();
    FixedDeposit b;
    b=FixedDeposit(a);
    b.showvalue();
    return 0;
}