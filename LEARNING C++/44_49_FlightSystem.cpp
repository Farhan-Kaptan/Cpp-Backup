#include <iostream>
using namespace std;
class Flight
{
protected:
    int FlightNumber;

public:
    Flight(int f) : FlightNumber(f) {}
    void displayFlightNumber()
    {
        cout << "Flight Number is " << FlightNumber;
    }
};

class RouteInfo : virtual public Flight
{
protected:
    string source, destination;

public:
    RouteInfo(int f, string s, string d) : Flight(f), source(s), destination(d) {}
    void displayRoute()
    {
        cout << "\nSource : " << source << "\nDestination : " << destination;
    }
};

class Logistics : virtual public Flight
{
protected:
    float fuelCapacity;

public:
    Logistics(int f, float fc) : Flight(f), fuelCapacity(fc) {}
    void displayFuel()
    {
        cout << "\nFuel Capacity : " << fuelCapacity;
    }
};

class InternationalFlight : public RouteInfo, public Logistics
{
    string visaRequirement;

public:
    InternationalFlight(int f, string s, string d, float fc, string v) : Flight(f), RouteInfo(f, s, d), Logistics(f, fc), visaRequirement(v) {}
    void displayManifest()
    {
        displayFlightNumber();
        displayRoute();
        displayFuel();
        cout << endl
             << visaRequirement;
    }
};
int main()
{
    InternationalFlight a(22, "Mumbai", "Madina", 40000, "Visa Required for Saudi Arabia.");
    a.displayManifest();
    return 0;
}