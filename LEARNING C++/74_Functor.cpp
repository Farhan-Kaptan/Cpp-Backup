#include <iostream>
#include<vector>
#include<algorithm>
#include<functional>
int  addbonus(int s){
    return s+5;
}
using namespace std;
int main() {
    vector<int> scores={45, 82, 67, 39, 91, 55, 78};
    transform(scores.begin(),scores.end(),scores.begin(),addbonus);
    sort(scores.begin(),scores.end(),greater<int>());
    cout<<"Scores : ";
    for(int n:scores)
    {
        cout<<n<<"  ";
    }
return 0;
}