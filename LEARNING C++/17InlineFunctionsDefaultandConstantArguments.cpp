#include <iostream>
using namespace std;
inline float calculatePackageCost(int units ,const float shippingCharge=50)
{ 
    return (units*100) + shippingCharge;

}
int main() {
    cout<<calculatePackageCost(4)<<endl;
    cout<<calculatePackageCost(4,5);
return 0;
}