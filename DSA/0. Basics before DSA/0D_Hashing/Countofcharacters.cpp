#include <iostream>
#include<fstream>
#include<map>
#include<vector>
using namespace std;
int main() {
    ifstream in("input.txt");
    string st;
    map<int,int> mpp;

    //precomputation
    while(!in.eof())
    {
        getline(in,st);
        for(char ch:st)
        {
            mpp[ch]++;
        }
    }

    int len ;
    char ch1;
    vector<int> vec(len);
    cout<<"How many Number of characters whose count you want  : ";
    cin>>len;
    cout<<"Enter characters : ";
    for(int i = 0;i<len;i++)
    {
        cin>>ch1;
        cout<<"Count of "<<ch1<<" = "<<mpp[ch1]<<endl;
    }
return 0;
}