#include <iostream>
using namespace std;
int main() {
    int num=7,a,guess=1;
    cout<<"We have selected a number from 1 to 20. If you guess it correct you win.\nEnter a number:";
    cin>>a;
 do   
 { 
    if(a==num)
    {break;}
    cout<<"\nSorry your guess is wrong.\nAttempt:"<<guess<<"\nEnter a new number:";
    cin>>a;
    guess++;
    }
    while(true);
    cout<<endl<<endl<<"CORRECT GUESS....";
    cout<<"\nTotal attempts taken:"<<guess;
 
return 0;
}