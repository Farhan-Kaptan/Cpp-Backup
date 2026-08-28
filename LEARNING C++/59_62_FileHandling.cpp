#include <iostream>
#include<fstream>
using namespace std;

int main() {
    int a ;
    cin>>a;
    string entry;
    ofstream out;
    out.open("Journal.txt");
    cout<<"Write your secret journal entry for today: ";
    cin.ignore();         
    getline(cin,entry);
    out<<entry;
    out.close();

    ifstream in;
    in.open("Journal.txt");
    cout<<"\n=== Reading Stored Journal Entry ===\n";
    while(!in.eof())
    {
        getline(in,entry);
        cout<<entry;
    }
    in.close();

return 0;
}