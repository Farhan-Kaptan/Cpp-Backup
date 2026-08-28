#include <iostream>
using namespace std;
class Gamer
{
    string username;
    static int activeplayers;

public:
    void login();
    void logout();
    static void showserverstatus(); // Static member functions can only use static data members
};

int Gamer::activeplayers;

void Gamer::login()
{
    cout << "Enter username:";
    cin >> username;
    activeplayers++;
}
void Gamer::logout()
{
    activeplayers--;
}
void Gamer::showserverstatus()
{
    cout << "Server Status: " << activeplayers << " Player Online." << endl;
}

int main()
{
    Gamer p1, p2, p3;
    p1.login();
    p2.login();
    p3.login();
    Gamer::showserverstatus();
    p1.logout();
    Gamer::showserverstatus();
    return 0;
}