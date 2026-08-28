#include <iostream>
#include<cmath>
using namespace std;
class Device
{
protected:
    string brand;

public:
    void showStatus();
};

class simpleCalculator : public Device
{
protected:
    double num1, num2;

public:
    void get_number1(double a, double b);
    void performsimplecalculations();
    void showStatus();
};

class ScientificCalculator
{
    protected:
    double snum1;
    public:
    void get_number2(double a);
    void performscientificcalculations();
    void showStatus();
};

class HybridCalculator: public simpleCalculator, public ScientificCalculator
{
public:
void resolveStatus();

};

// ------------------------------------------------------------------------------------------------------------------------------------------

void Device::showStatus()
{
    cout << "[Device Status]: Power grid connected."<<endl;
}

void simpleCalculator::get_number1(double a, double b)
{
    num1 = a;
    num2 = b;
}
void simpleCalculator::performsimplecalculations()
{
    cout << num1 << "+" << num2 << "=" << num1 + num2 << endl;
    cout << num1 << "-" << num2 << "=" << num1 - num2 << endl;
    cout << num1 << "*" << num2 << "=" << num1 * num2 << endl;
    if (num2 != 0)
    cout << num1 << "/" << num2 << "=" << num1 / num2 << endl;
    else
    cout << num1 << "/" << num2 << "=" << "Not Defined" << endl;
}
void simpleCalculator::showStatus()
{
    cout << "[Simple Calc]: Basic operational modules active."<<endl;
}

void ScientificCalculator::get_number2(double a)
{
    snum1=a;
}
void ScientificCalculator::performscientificcalculations(){
    cout<<"The square root of "<<snum1<<" is "<<sqrt(snum1)<<endl;
    cout<<"The cube root of "<<snum1<<" is "<<cbrt(snum1)<<endl;
    cout<<"The square of "<<snum1<<" is "<<snum1*snum1<<endl;
    cout<<"The cube of "<<snum1<<" is "<<snum1*snum1*snum1<<endl;
}
void ScientificCalculator::showStatus()
{
    cout<<"[Scientific Calc]: Advanced mathematical matrix ready."<<endl;
}

void HybridCalculator::resolveStatus()
{
    Device::showStatus();
    simpleCalculator::showStatus();
    ScientificCalculator::showStatus();
}
// ----------------------------------------------------------------------------------------------------------------------------------

int main()
{
HybridCalculator a;
a.resolveStatus();
a.get_number1(4,5);
a.performsimplecalculations();
a.get_number2(5);
a.performscientificcalculations();
    return 0;
}