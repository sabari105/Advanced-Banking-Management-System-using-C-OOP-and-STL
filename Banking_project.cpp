#include <iostream>
#include <vector>
#include <string>
using namespace std;

// ================= ACCOUNT CLASS =================
class Account
{
private:
    int accountNumber;
    string name;
    string type;
    long long balance;

public:

    Account(int accNo, string n, string t, long long b)
    {
        accountNumber = accNo;
        name = n;
        type = t;
        balance = b;
    }

    int getAccountNumber()
    {
        return accountNumber;
    }

    string getName()
    {
        return name;
    }

    long long getBalance()
    {
        return balance;
    }

    void deposit(double amount)
    {
        balance += amount;
    }

    bool withdraw(double amount)
    {
        if(amount > balance)
            return false;

        balance -= amount;
        return true;
    }

    void showDetails()
    {
        cout << "\n-------------------------\n";
        cout << "Account Number : " << accountNumber << endl;
        cout << "Name           : " << name << endl;
        cout << "Type           : " << type << endl;
        cout << "Balance        : " << balance << endl;
    }
};


// ================= BANK CLASS =================
class Bank
{
private:

    vector<Account> accounts;

    int accountSeed = 1001;


    int findIndex(int accNo)
    {
        for(int i = 0; i < accounts.size(); i++)
        {
            if(accounts[i].getAccountNumber() == accNo)
                return i;
        }

        return -1;
    }


public:

    void addCustomer()
    {
        string name, type;
        long long balance;

        cout << "Enter name: ";
        cin >> name;

        cout << "Enter account type: ";
        cin >> type;

        cout << "Enter initial balance: ";
        cin >> balance;

        accounts.push_back(
            Account(accountSeed, name, type, balance)
        );

        cout << "Account Created Successfully\n";
        cout << "Account Number: " << accountSeed << endl;

        accountSeed++;
    }



    void viewAllCustomers()
    {
        if(accounts.empty())
        {
            cout << "No customers found.\n";
            return;
        }

        for(auto &acc : accounts)
        {
            acc.showDetails();
        }
    }



    void searchCustomer()
    {
        int accNo;

        cout << "Enter account number: ";
        cin >> accNo;

        int index = findIndex(accNo);

        if(index == -1)
        {
            cout << "Customer not found.\n";
            return;
        }

        accounts[index].showDetails();
    }



    void depositMoney()
    {
        int accNo;
        double amount;

        cout << "Enter account number: ";
        cin >> accNo;

        int index = findIndex(accNo);

        if(index == -1)
        {
            cout << "Customer not found.\n";
            return;
        }

        cout << "Enter amount: ";
        cin >> amount;

        accounts[index].deposit(amount);

        cout << "Deposit successful.\n";
    }



    void withdrawMoney()
    {
        int accNo;
        double amount;

        cout << "Enter account number: ";
        cin >> accNo;

        int index = findIndex(accNo);

        if(index == -1)
        {
            cout << "Customer not found.\n";
            return;
        }

        cout << "Enter amount: ";
        cin >> amount;

        if(accounts[index].withdraw(amount))
            cout << "Withdraw successful.\n";
        else
            cout << "Insufficient balance.\n";
    }



    void transferMoney()
    {
        int fromAcc, toAcc;
        double amount;

        cout << "From account: ";
        cin >> fromAcc;

        cout << "To account: ";
        cin >> toAcc;

        cout << "Amount: ";
        cin >> amount;


        int fromIndex = findIndex(fromAcc);
        int toIndex = findIndex(toAcc);


        if(fromIndex == -1 || toIndex == -1)
        {
            cout << "Invalid account.\n";
            return;
        }


        if(accounts[fromIndex].withdraw(amount))
        {
            accounts[toIndex].deposit(amount);

            cout << "Transfer successful.\n";
        }
        else
        {
            cout << "Insufficient balance.\n";
        }
    }
};


// ================= LOGIN =================
bool login()
{
    string username, password;

    cout << "Admin Username: ";
    cin >> username;

    cout << "Password: ";
    cin >> password;


    if(username == "Sabari" && password == "coder")
        return true;


    return false;
}



// ================= MAIN =================
int main()
{
    Bank bank;


    cout << "\n===== DMK BANK =====\n";


    if(!login())
    {
        cout << "Access Denied.\n";
        return 0;
    }


    cout << "Access Granted.\n";


    while(true)
    {
        int choice;

        cout << "\n========== MENU ==========\n";

        cout << "1. Add Customer\n";
        cout << "2. View All Customers\n";
        cout << "3. Search Customer\n";
        cout << "4. Deposit\n";
        cout << "5. Withdraw\n";
        cout << "6. Transfer\n";
        cout << "7. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;


        switch(choice)
        {
            case 1:
                bank.addCustomer();
                break;

            case 2:
                bank.viewAllCustomers();
                break;

            case 3:
                bank.searchCustomer();
                break;

            case 4:
                bank.depositMoney();
                break;

            case 5:
                bank.withdrawMoney();
                break;

            case 6:
                bank.transferMoney();
                break;

            case 7:
                cout << "Thank you.\n";
                return 0;

            default:
                cout << "Invalid choice.\n";
        }
    }
}