#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

class Account {
    int acno;
    char name[50];
    char type;
    int balance;

public:
    void createAccount();
    void showAccount() const;
    void deposit(int);
    void withdraw(int);
    void modifyAccount();
    void report() const;
    int retacno() const;
    string toString() const;
    void fromString(const string &);
};

void Account::createAccount() {
    cout << "\nEnter Account Number: ";
    cin >> acno;
    cin.ignore();
    cout << "Enter Name: ";
    cin.getline(name, 50);
    cout << "Enter Type (C/S): ";
    cin >> type;
    type = toupper(type);
    cout << "Enter Initial Balance: ";
    cin >> balance;
    cout << "\nAccount Created Successfully!\n";
}

void Account::showAccount() const {
    cout << "\nAccount No.: " << acno;
    cout << "\nName       : " << name;
    cout << "\nType       : " << type;
    cout << "\nBalance    : " << balance << "\n";
}

void Account::deposit(int amt) { balance += amt; }
void Account::withdraw(int amt) {
    if (balance >= amt) balance -= amt;
    else cout << "\nInsufficient Balance!\n";
}

void Account::modifyAccount() {
    cin.ignore();
    cout << "\nModify Name: ";
    cin.getline(name,50);
    cout << "Modify Type (C/S): ";
    cin >> type;
    type = toupper(type);
    cout << "Modify Balance: ";
    cin >> balance;
    cout << "\nAccount Modified Successfully!\n";
}

void Account::report() const {
    cout << setw(10) << acno << setw(25) << name << setw(10) << type << setw(10) << balance << endl;
}

int Account::retacno() const { return acno; }

string Account::toString() const {
    string line = to_string(acno) + "," + string(name) + "," + type + "," + to_string(balance);
    return line;
}

void Account::fromString(const string &line) {
    int pos1 = line.find(',');
    int pos2 = line.find(',', pos1+1);
    int pos3 = line.find(',', pos2+1);

    acno = stoi(line.substr(0,pos1));
    string n = line.substr(pos1+1,pos2-pos1-1);
    for(int i=0;i<50;i++) name[i]='\0';
    n.copy(name, n.length());
    type = line[pos2+1];
    balance = stoi(line.substr(pos3+1));
}

// ---------- File Handling Functions ----------
void writeAccount() {
    Account ac;
    ac.createAccount();
    ofstream outFile("bankdata.txt", ios::app);
    outFile << ac.toString() << endl;
    outFile.close();
}

void displayAll() {
    Account ac;
    ifstream inFile("bankdata.txt");
    if (!inFile) { cout << "\nNo records found.\n"; return; }

    cout << "\nACCOUNT HOLDER LIST\n";
    cout << setw(10) << "AccNo" << setw(25) << "Name" << setw(10) << "Type" << setw(10) << "Balance\n";
    cout << "--------------------------------------------------------------\n";

    string line;
    while (getline(inFile,line)) {
        ac.fromString(line);
        ac.report();
    }
    inFile.close();
}

void displayAccount(int n) {
    Account ac;
    ifstream inFile("bankdata.txt");
    bool found = false;
    string line;
    while(getline(inFile,line)) {
        ac.fromString(line);
        if(ac.retacno()==n) { ac.showAccount(); found=true; }
    }
    inFile.close();
    if(!found) cout << "\nAccount Not Found!\n";
}

void depositWithdraw(int n,int option) {
    Account ac;
    ifstream inFile("bankdata.txt");
    ofstream outFile("temp.txt");
    bool found=false;
    string line;
    while(getline(inFile,line)) {
        ac.fromString(line);
        if(ac.retacno()==n) {
            ac.showAccount();
            int amt;
            if(option==1){ cout<<"Enter Amount to Deposit: "; cin>>amt; ac.deposit(amt);}
            else{ cout<<"Enter Amount to Withdraw: "; cin>>amt; ac.withdraw(amt);}
            found=true;
        }
        outFile << ac.toString() << endl;
    }
    inFile.close();
    outFile.close();
    remove("bankdata.txt");
    rename("temp.txt","bankdata.txt");
    if(found) cout<<"\nTransaction Completed!\n";
    else cout<<"\nAccount Not Found!\n";
}

void deleteAccount(int n) {
    Account ac;
    ifstream inFile("bankdata.txt");
    ofstream outFile("temp.txt");
    bool found=false;
    string line;
    while(getline(inFile,line)) {
        ac.fromString(line);
        if(ac.retacno()!=n) outFile << ac.toString() << endl;
        else found=true;
    }
    inFile.close();
    outFile.close();
    remove("bankdata.txt");
    rename("temp.txt","bankdata.txt");
    if(found) cout<<"\nAccount Closed Successfully!\n";
    else cout<<"\nAccount Not Found!\n";
}

void modifyAccount(int n) {
    Account ac;
    ifstream inFile("bankdata.txt");
    ofstream outFile("temp.txt");
    bool found=false;
    string line;
    while(getline(inFile,line)) {
        ac.fromString(line);
        if(ac.retacno()==n) {
            ac.showAccount();
            ac.modifyAccount();
            found=true;
        }
        outFile << ac.toString() << endl;
    }
    inFile.close();
    outFile.close();
    remove("bankdata.txt");
    rename("temp.txt","bankdata.txt");
    if(found) cout<<"\nAccount Updated Successfully!\n";
    else cout<<"\nAccount Not Found!\n";
}

// ---------- Main Menu ----------
int main() {
    int choice,num;
    do{
        cout<<"\n\n===========================";
        cout<<"\nBANK MANAGEMENT SYSTEM";
        cout<<"\n===========================\n";
        cout<<"1. NEW ACCOUNT\n";
        cout<<"2. DEPOSIT AMOUNT\n";
        cout<<"3. WITHDRAW AMOUNT\n";
        cout<<"4. BALANCE ENQUIRY\n";
        cout<<"5. ALL ACCOUNT HOLDER LIST\n";
        cout<<"6. CLOSE AN ACCOUNT\n";
        cout<<"7. MODIFY AN ACCOUNT\n";
        cout<<"8. EXIT\n";
        cout<<"Select Your Option (1-8): ";
        cin>>choice;

        switch(choice){
            case 1: writeAccount(); break;
            case 2: cout<<"Enter Account No.: "; cin>>num; depositWithdraw(num,1); break;
            case 3: cout<<"Enter Account No.: "; cin>>num; depositWithdraw(num,2); break;
            case 4: cout<<"Enter Account No.: "; cin>>num; displayAccount(num); break;
            case 5: displayAll(); break;
            case 6: cout<<"Enter Account No.: "; cin>>num; deleteAccount(num); break;
            case 7: cout<<"Enter Account No.: "; cin>>num; modifyAccount(num); break;
            case 8: cout<<"Exiting...\n"; break;
            default: cout<<"Invalid Option!\n";
        }
    }while(choice!=8);
    return 0;
}
