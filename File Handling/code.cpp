#include <iostream>
#include<fstream>
#include<vector>
#include<algorithm>
using namespace std;
int main() {
    float sum=0;
    ifstream in;
    in.open("input.txt");
    vector<float> vec;
    float i;
    while(!in.eof())
    {
        in>>i;
        vec.emplace_back(float(i));
    }

    ofstream out("output.txt");
    sort(vec.begin(),vec.end());
    for(auto it : vec)
    {
        out<<it<<endl;
    }
    out<<"Maximum Value = "<<vec.back()<<endl;
    out<<"Minimum Value = "<<vec.front()<<endl;
    for(auto it : vec)
    {
        sum+=it;
    }
    out<<"Sum of all values = "<<sum<<endl;
    out<<"Average = "<<float(sum)/vec.size();
return 0;
}