#include <iostream>
#include <vector>
using namespace std;
void display(vector<int> &v)
{
    cout << "The content in the vector : ";
    for (int i = 0; i < v.size(); i++)
    {
        // cout<<v.at(i)<<"  ";
        cout << v[i] << "  ";
    }
    cout<<endl;
}

int main()
{
    int n;
    cout << "Please enter the number of scores you want to store:";
    cin >> n;
    vector<int> score;

    for (int i = 0; i < n; i++)
    {
        // cout<<"Enter score number "<<i+1<<" : ";     Will work when we will already initialize vector means -- vector<int> score(n);
        // cin>>score[i];
        int sn;
        cout << "Enter score number " << i + 1 << " : ";
        cin >> sn;
        score.push_back(sn);
    }
    display(score);

    // vector<int> :: iterator it;
    // for ( it= score.begin();it!=score.end();i++)
    // {
    //  cout<<*it<<"  ";
    // }

    cout<<"Content of vector shown using iterator : ";
    for (auto it = score.begin(); it != score.end(); it++)
    {
        cout << *it << "  ";
    }
    cout<<"\nSize of vector : "<<score.size()<<endl;
    cout<<"Capacity of vector : "<<score.capacity()<<endl;
    
    
    score.insert(score.begin(),99);
    display(score);
    score.pop_back();
    display(score);
    return 0;

}