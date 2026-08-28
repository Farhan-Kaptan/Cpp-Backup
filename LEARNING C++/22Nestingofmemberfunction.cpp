#include <iostream>
using namespace std;
class BinaryChecker
{
  string binaryStr;
  void checkbinary()
  {
    for (int i = 0; i < binaryStr.length(); i++)
    {
      if (binaryStr.at(i) != '0' && binaryStr.at(i) != '1')
      {
        cout << "Error: Invalid binary format.";
        exit(0);
      }
    }
  }

public:
  void readBinaryString()
  {
    cout << "Enter a binary number:";
    cin >> binaryStr;
    checkbinary();
  }
  void onescomplement()
  {
    for (int i = 0; i < binaryStr.length(); i++)
    {
      if (binaryStr.at(i) == '0')
        binaryStr.at(i) = '1';
      else
        binaryStr.at(i) = '0';
    }
    cout << "One's complement:" << binaryStr;
  }
};





int main()
{
  BinaryChecker b1;
  b1.readBinaryString();
  b1.onescomplement();
  return 0;
}