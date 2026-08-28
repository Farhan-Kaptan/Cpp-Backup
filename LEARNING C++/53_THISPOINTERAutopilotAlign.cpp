#include <iostream>
using namespace std;
class FlightCoordinate
{
   double latitude, longitude;

public:
   FlightCoordinate(double latitude, double longitude)
   {
      this->latitude = latitude;
      this->longitude = longitude;
   }
   FlightCoordinate& updatelatitude(double latitude)
   {
      this->latitude = latitude;
      return *this;
   }
   void printCoordinate()
   {
      cout << "Longitudes : " << longitude << "\nLatitude : " << latitude<<endl;
   }
};
int main()
{
FlightCoordinate f(24.43,43.53);
f.printCoordinate();
f.updatelatitude(34.63).printCoordinate();
   return 0;
}