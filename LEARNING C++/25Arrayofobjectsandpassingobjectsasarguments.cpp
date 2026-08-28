#include <iostream>
using namespace std;
class player
{
    string name;
    int score;

public:
    void setscore();
    void displayPlayer();
    void calculateTeamScore(player p1, player p2);
};

void player::setscore()
{
    cout << "Enter Player Name:";
    cin >> name;
    cout << "Enter Score:";
    cin >> score;
}
void player::displayPlayer()
{
    cout << "Player Name:" << name<<endl;
    cout << "Score:" << score<<endl;
}
void player::calculateTeamScore(player p1, player p2)
{
    cout << "Combined Team Score: " << p1.score + p2.score << " Points.";
}
int main()
{
    player o[2];
    for (int i = 0; i < 2; i++)
    {
        cout << "Player " << i + 1 << ":" << endl;
        o[i].setscore();
    }
    cout<<"\n\n\n";
    o[0].displayPlayer();
    o[1].displayPlayer();
    o[0].calculateTeamScore(o[0], o[1]);
    return 0;
}