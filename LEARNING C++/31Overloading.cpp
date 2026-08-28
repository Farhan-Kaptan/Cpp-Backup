#include <iostream>
using namespace std;
class track
{
    string title;
    string artist;
    int durationinseconds;

public:
    track()
    {
        title = "Untitled";
        artist = "Unknown";
        durationinseconds = 0;
    }
    track(string songtitle, string artistname)
    {
        title = songtitle;
        artist = artistname;
        durationinseconds = 180;
    }
    track(string songtitle, string artistname, int seconds)
    {
        title = songtitle;
        artist = artistname;
        durationinseconds = seconds;
    }
    void playtrack()
    {
        cout << "Track Title : " << title << endl;
        cout << "Artist Name : " << artist << endl;
        cout << "Duration : " << durationinseconds << "s" << endl  << endl;
    }
};
int main()
{
    track a;
    a.playtrack();
    track b("Sunte Hai ke Mehshar Me ", "Ala Hazrat");
    b.playtrack();
    track c("Sarkar Karam Kardo Hu Bhikari Me Tumhara", "Mufti AbdulMajid Riyazi", 300);
    c.playtrack();
    return 0;
}