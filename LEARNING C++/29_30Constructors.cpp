#include <iostream>
using namespace std;
class Thermostat
{
    string roomname;
    float currenttemperature;

public:
    Thermostat()
    {
        roomname = "Living Room";
        currenttemperature = 22.0;
        cout << "Default Thermostat booted."<<endl;
    }
    Thermostat(string name, float temp)
    {
        roomname = name;
        currenttemperature = temp;
        cout << "Custom Thermostat Configured."<<endl;
    }
    void display()
    {
        cout << "The " << roomname << " temperature is " << currenttemperature << endl;
    }
};
int main()
{
    Thermostat a;
    a.display();
    Thermostat b("Bedroom", 25);
    b.display();
    return 0;
}