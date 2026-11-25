#include <iostream>
using namespace std;
bool Palindrome_check(string st, int i = 0)
{
    if(i >= st.length() / 2) return 1;
    if(st[i] != st[st.length() - i - 1]) return 0;
    else return Palindrome_check(st, i + 1);
}
int main() {
    string st;
    cout << "Enter a string: ";
    getline(cin, st);
    if(Palindrome_check(st)) 
        cout << "String is palindrome";
    else
        cout << "String is not palindrome";
return 0;
}