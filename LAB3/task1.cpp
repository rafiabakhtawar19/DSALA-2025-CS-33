#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

// ================= PERMISSION FLAGS =================
#define CAN_WITHDRAW 1
#define CAN_DEPOSIT 2
#define CAN_TRANSFER 4
#define VIP 8

// ================= BASE CLASS =================
class Account
{
protected:
    int accountId;
    string name;
    double balance;
    unsigned int permissions;
    vector<double> transactions;

public:
    Account(int id = 0, string n = "", double b = 0, unsigned int p = 0)
    {
        accountId = id;
        name = n;
        balance = b;
        permissions = p;
    }

    virtual void deposit(double amount) = 0;
    virtual void withdraw(double amount) = 0;

    virtual void show()
    {
        cout << "\nID: " << accountId
             << "\nName: " << name
             << "\nBalance: " << balance
             << "\nPermissions: " << permissions << endl;
    }

    virtual string getType() = 0;

    // ================= FILE SAVE =================
    virtual void save(ofstream &out)
    {
        out << "ACCOUNT " << getType() << endl;
        out << accountId << " " << name << " " << balance << " " << permissions << endl;
        out << "TRANSACTIONS" << endl;

        for (double t : transactions)
            out << t << endl;
    }

    // ================= FILE LOAD =================
    virtual void load(ifstream &in)
    {
        in >> accountId >> name >> balance >> permissions;

        string word;
        in >> word; // TRANSACTIONS

        double val;
        while (in.peek() != 'A' && !in.eof())
        {
            if (!(in >> val)) break;
            transactions.push_back(val);
        }
    }

    int getId() { return accountId; }
    unsigned int getPermissions() { return permissions; }

    virtual ~Account() {}
};

// ================= SAVINGS ACCOUNT =================
class SavingsAccount : public Account
{
public:
    SavingsAccount(int id = 0, string n = "", double b = 0, unsigned int p = 0)
        : Account(id, n, b, p) {}

    void deposit(double amount)
    {
        if (permissions & CAN_DEPOSIT)
        {
            balance += amount;
            transactions.push_back(amount);
            cout << "Deposit successful\n";
        }
        else
            cout << "Permission denied\n";
    }

    void withdraw(double amount)
    {
        if (permissions & CAN_WITHDRAW)
        {
            if (balance >= amount)
            {
                balance -= amount;
                transactions.push_back(-amount);
                cout << "Withdraw successful\n";
            }
            else
                cout << "Insufficient balance\n";
        }
        else
            cout << "Permission denied\n";
    }

    string getType() { return "Savings"; }
};

// ================= CURRENT ACCOUNT =================
class CurrentAccount : public Account
{
public:
    CurrentAccount(int id = 0, string n = "", double b = 0, unsigned int p = 0)
        : Account(id, n, b, p) {}

    void deposit(double amount)
    {
        if (permissions & CAN_DEPOSIT)
        {
            balance += amount;
            transactions.push_back(amount);
            cout << "Deposit successful\n";
        }
        else
            cout << "Permission denied\n";
    }

    void withdraw(double amount)
    {
        if (permissions & CAN_WITHDRAW)
        {
            balance -= amount; // overdraft allowed
            transactions.push_back(-amount);
            cout << "Withdraw successful\n";
        }
        else
            cout << "Permission denied\n";
    }

    string getType() { return "Current"; }
};

// ================= HELPER FUNCTION =================
Account* findAccount(vector<Account*> &accounts, int id)
{
    for (auto acc : accounts)
        if (acc->getId() == id)
            return acc;
    return nullptr;
}

// ================= SAVE ALL =================
void saveAll(vector<Account*> &accounts)
{
    ofstream out("bank.txt");

    for (auto acc : accounts)
        acc->save(out);

    out.close();
    cout << "Saved to file\n";
}

// ================= LOAD ALL =================
void loadAll(vector<Account*> &accounts)
{
    ifstream in("bank.txt");

    string word, type;

    while (in >> word)
    {
        if (word == "ACCOUNT")
        {
            in >> type;

            Account *acc = nullptr;

            if (type == "Savings")
                acc = new SavingsAccount();
            else
                acc = new CurrentAccount();

            acc->load(in);
            accounts.push_back(acc);
        }
    }

    in.close();
    cout << "Loaded from file\n";
}

// ================= MAIN =================
int main()
{
    vector<Account*> accounts;
    int choice;

    do
    {
        cout << "\n1. Create Account\n2. Deposit\n3. Withdraw\n4. Show\n5. Save\n6. Load\n7. Exit\n";
        cin >> choice;

        if (choice == 1)
        {
            int id, type;
            string name;
            double bal;
            unsigned int perm;

            cout << "Enter ID Name Balance Permissions: ";
            cin >> id >> name >> bal >> perm;

            cout << "1. Savings  2. Current: ";
            cin >> type;

            Account *acc;

            if (type == 1)
                acc = new SavingsAccount(id, name, bal, perm);
            else
                acc = new CurrentAccount(id, name, bal, perm);

            accounts.push_back(acc);
        }

        else if (choice == 2)
        {
            int id;
            double amt;
            cout << "Enter ID & Amount: ";
            cin >> id >> amt;

            Account *acc = findAccount(accounts, id);
            if (acc) acc->deposit(amt);
        }

        else if (choice == 3)
        {
            int id;
            double amt;
            cout << "Enter ID & Amount: ";
            cin >> id >> amt;

            Account *acc = findAccount(accounts, id);
            if (acc) acc->withdraw(amt);
        }

        else if (choice == 4)
        {
            for (auto acc : accounts)
                acc->show();
        }

        else if (choice == 5)
            saveAll(accounts);

        else if (choice == 6)
            loadAll(accounts);

    } while (choice != 7);

    // ===== MEMORY CLEANUP =====
    for (auto acc : accounts)
        delete acc;

    return 0;
}