#include <iostream>
using namespace std;
class UserProfile
{
    string username;
    string accountType;
    int storageLimitGB;

public:
    UserProfile(string name, string type = "Basic", int limit = 15);
    void showProfile();
};  
UserProfile::UserProfile(string name, string type , int limit) //If outside class if we put default values once 
{                                                              //it will throw an error   
  username = name;
    accountType = type;
    storageLimitGB = limit;
}
void UserProfile::showProfile()
{
    cout << "Username: " << username << endl;
    cout << "Account Type: " << accountType << endl;
    cout << "Storage Limit: " << storageLimitGB << " GB" << endl;
}
int main()
{
UserProfile a("Farhan");
a.showProfile();
    return 0;
}