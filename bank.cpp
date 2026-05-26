#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

class BankAccount
{
private:
    int accNo;
    char name[50];
    float balance;

public:
    void createAccount();
    void showAccount() const;
    void deposit(int);
    void withdraw(int);
    int getAccNo() const;
    int getBalance() const;
};

// Create Account
void BankAccount::createAccount()
{
    cout << "\nEnter Account Number : ";
    cin >> accNo;

    cout << "Enter Account Holder Name : ";
    cin.ignore();
    cin.getline(name, 50);

    cout << "Enter Initial Balance : ";
    cin >> balance;

    cout << "\nAccount Created Successfully!\n";
}

// Display Account Details
void BankAccount::showAccount() const
{
    cout << "\nAccount Number : " << accNo;
    cout << "\nAccount Holder : " << name;
    cout << "\nBalance : " << balance << endl;
}

// Deposit Amount
void BankAccount::deposit(int amount)
{
    balance += amount;
}

// Withdraw Amount
void BankAccount::withdraw(int amount)
{
    if(amount <= balance)
    {
        balance -= amount;
    }
    else
    {
        cout << "\nInsufficient Balance!\n";
    }
}

// Return Account Number
int BankAccount::getAccNo() const
{
    return accNo;
}

// Return Balance
int BankAccount::getBalance() const
{
    return balance;
}

// Function Declarations
void writeAccount();
void displayAccount(int);
void depositWithdraw(int, int);
void displayAll();

// Write Account to File
void writeAccount()
{
    BankAccount ac;
    ofstream outFile;

    outFile.open("account.dat", ios::binary | ios::app);

    ac.createAccount();

    outFile.write(reinterpret_cast<char *> (&ac), sizeof(BankAccount));

    outFile.close();
}

// Display Specific Account
void displayAccount(int n)
{
    BankAccount ac;
    bool found = false;

    ifstream inFile;
    inFile.open("account.dat", ios::binary);

    while(inFile.read(reinterpret_cast<char *> (&ac), sizeof(BankAccount)))
    {
        if(ac.getAccNo() == n)
        {
            ac.showAccount();
            found = true;
        }
    }

    inFile.close();

    if(!found)
    {
        cout << "\nAccount Not Found!\n";
    }
}

// Deposit or Withdraw
void depositWithdraw(int n, int option)
{
    int amount;
    bool found = false;

    BankAccount ac;

    fstream file;
    file.open("account.dat", ios::binary | ios::in | ios::out);

    while(!file.eof() && found == false)
    {
        file.read(reinterpret_cast<char *> (&ac), sizeof(BankAccount));

        if(ac.getAccNo() == n)
        {
            ac.showAccount();

            if(option == 1)
            {
                cout << "\nEnter Amount to Deposit : ";
                cin >> amount;
                ac.deposit(amount);
            }

            if(option == 2)
            {
                cout << "\nEnter Amount to Withdraw : ";
                cin >> amount;
                ac.withdraw(amount);
            }

            int pos = (-1) * static_cast<int>(sizeof(BankAccount));
            file.seekp(pos, ios::cur);

            file.write(reinterpret_cast<char *> (&ac), sizeof(BankAccount));

            cout << "\nTransaction Successful!\n";

            found = true;
        }
    }

    file.close();

    if(!found)
    {
        cout << "\nAccount Not Found!\n";
    }
}

// Display All Accounts
void displayAll()
{
    BankAccount ac;

    ifstream inFile;
    inFile.open("account.dat", ios::binary);

    cout << "\n\n========== ALL ACCOUNTS ==========\n";

    while(inFile.read(reinterpret_cast<char *> (&ac), sizeof(BankAccount)))
    {
        ac.showAccount();
        cout << "---------------------------------\n";
    }

    inFile.close();
}

// Main Function
int main()
{
    int choice;
    int number;

    do
    {
        cout << "\n\n===== BANK MANAGEMENT SYSTEM =====";
        cout << "\n1. Create Account";
        cout << "\n2. Deposit Amount";
        cout << "\n3. Withdraw Amount";
        cout << "\n4. Balance Enquiry";
        cout << "\n5. Display All Accounts";
        cout << "\n6. Exit";
        cout << "\n\nEnter Your Choice : ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                writeAccount();
                break;

            case 2:
                cout << "\nEnter Account Number : ";
                cin >> number;
                depositWithdraw(number, 1);
                break;

            case 3:
                cout << "\nEnter Account Number : ";
                cin >> number;
                depositWithdraw(number, 2);
                break;

            case 4:
                cout << "\nEnter Account Number : ";
                cin >> number;
                displayAccount(number);
                break;

            case 5:
                displayAll();
                break;

            case 6:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 6);

    return 0;
}