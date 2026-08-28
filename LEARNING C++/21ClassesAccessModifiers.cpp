#include <iostream>
using namespace std;
class BankAccount
{
    private:
    int AccountNum;
    float balance;
    public:
    void initializeAccount(int accNum, double initialBalance);
    void depositMoney(double amount);
    void displayDetails();
};

void BankAccount::initializeAccount(int accNum, double initialBalance)
{
    AccountNum= accNum;
    balance= initialBalance;
}

void BankAccount:: depositMoney(double amount)
{
    balance = balance + amount;
}

void BankAccount::displayDetails()
{
    cout<<AccountNum<<endl;
    cout<<balance;

}
int main() {
    BankAccount op;
    op.initializeAccount(101,500);
    op.depositMoney(150.5);
    op.displayDetails();
return 0;
}