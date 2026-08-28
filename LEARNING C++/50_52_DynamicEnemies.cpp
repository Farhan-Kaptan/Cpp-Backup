#include <iostream>
using namespace std;
class Enemy
{
    string type;
    int health;

public:
    void configureEnemy(string type, int health)
    {
        this->type = type;
        this->health = health;
    }
    void takeDamage(int damage)
    {
        health = health - damage;
        cout << type << " took damage! Remaining Health: " << health << endl;
    }
};
int main()
{
    int e, health;
    string type;
    cout << "How many enemies are in this wave? ";
    cin >> e;
    Enemy *p = new Enemy[e];
    Enemy *q = p;
    Enemy *n = p;

    for (int i = 0; i < e; i++)
    {
        cout << "\nEnter the type of Enemy" << i + 1 << ": ";
        cin >> type;
        cout << "Enter the health of " << type << " : ";
        cin >> health;
        p->configureEnemy(type, health);
        p++;
    }
    cout<<endl<<endl;
    for (int i = 0; i < e; i++)
    {
        q->takeDamage(20);
        q++;
    }
    delete[] n;
   
    return 0;
}