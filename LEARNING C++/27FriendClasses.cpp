#include <iostream>
using namespace std;

class CPU
{
    int clockspeed, temperature;

public:
    void setCPUstats(int speed, int temp)
    {
        clockspeed = speed;
        temperature = temp;
    }
    friend class systemOptimizer;
};
class systemOptimizer
{
public:
    void doubleClockSpeed(CPU &c)
    {
        c.clockspeed = c.clockspeed * 2;
    }
    void coolDown(CPU &c)
    {
        c.temperature = c.temperature - 15;
    }
    void showStatus(CPU c)
    {
        cout << "The current Clock Speed is " << c.clockspeed<<endl;
        cout << "The current Temperature is " << c.temperature;
    }
};
int main()
{
    CPU a;
    systemOptimizer b;
    a.setCPUstats(50, 37);
    b.doubleClockSpeed(a);
    b.coolDown(a);
    b.showStatus(a);
    return 0;
}