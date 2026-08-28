#include <iostream>
using namespace std;
class device
{
protected:
    string brand;
    float powerComsumptionsKW;

public:
    void setDeviceDetails(string b, float p)
    {
        brand = b;
        powerComsumptionsKW = p;
    }
};
class Smartlight : public device
{
    int brightnessLevel;

public:
    void setSmartDetails(int brightness)
    {
        brightnessLevel = brightness;
    }
    //  "Brand: [brand] | Base Power: [powerConsumptionKW] kW | Current Brightness: [brightnessLevel]%
    void CalculateRunningStats()
    {
        cout << "Brand: " << brand << " | Base Power: " << powerComsumptionsKW
             << " kW | Current Brightness: " << brightnessLevel << "%" << endl
             << "Current Power Usage: " << powerComsumptionsKW * (float(brightnessLevel) / 100);
    }
};
int main()
{
    Smartlight a;
    a.setDeviceDetails("Reliance", 3);
    a.setSmartDetails(50);
    a.CalculateRunningStats();
    return 0;
}