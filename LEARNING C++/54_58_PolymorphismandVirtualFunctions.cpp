#include <iostream>
using namespace std;
class MediaContent
{
protected:
    string title;
    float rating;

public:
    MediaContent(string t, float r) : title(t), rating(r) {}
    virtual void play() = 0;
};

class Movie : public MediaContent
{
    float durationHours;

public:
    Movie(string t, float r, float d) : MediaContent(t, r), durationHours(d) {}
    void play()
    {
        cout << " Streaming Movie: " << title << " (" << durationHours << " hours) | Rating: " << rating << " stars"<<endl;
    }
};

class AudioContent : public MediaContent
{
    string hostName;

public:
    AudioContent(string t, float r, string h) : MediaContent(t, r), hostName(h) {}
    void play()
    {
        cout << " Playing Podcast: " << title << " hosted by " << hostName << " | Rating: " << rating << "stars"<<endl;
    }
};
int main()
{
    MediaContent *p[2];
    p[0]= new Movie("Inception", 4.8, 2.5);
    p[1] = new AudioContent("The Tech Wave", 4.5, "Sarah Jenkins");
    for(int i=0; i<2;i++)
    {
        p[i]->play();
    }
    delete p[0];
    delete p[1];
        return 0;
}