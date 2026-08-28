#include <iostream>
using namespace std;
template<class K=int , class V=string>
class Cache
{
    K type;
    V value;
    public:
    Cache(K t , V v):type(t),value(v){}
    void display();
};

template<class K , class V>
void Cache<K,V>::display(){
    cout<<"Type : "<<type<<"\nValue:"<<value<<endl;
}

template<typename T>
void compareData(T a, T b )
{
    if(a==b)
    {
        cout<<"[Template Version] Match!"<<endl;
    }
    else
    {
        cout<<"[Template Version] Not Match!"<<endl;
    }
}

void compareData(int a, int b)
{
    if(a==b)
    {
        cout<<"[Exact Int Version] Match!"<<endl;
    }
    else{
        cout<<"[Exact Int Version] No Match!"<<endl;
    }
}

int main() {
    Cache<> a(3,"love");
    a.display();
    Cache<string,double> b("Foreign",5.45);
    b.display();
    compareData(10,10);
    compareData("this","these");
return 0;
}