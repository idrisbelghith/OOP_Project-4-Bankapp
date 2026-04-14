#pragma once
#include <iostream>
#include <iomanip>
#include "MainScreen.h"
#include "BankClient.h"
#include <vector>

using namespace std;

class TransectionScreen : public MainScreen
{
private:
 

   

    static void _ShowDepositScreen() {
        MainScreen::Mainscreen("Deposit Screen");
        string AccNum;
        cout << "\nPlease Enter Account Number: ";
        cin >> AccNum;

        while (!BankClient::IsClientExist(AccNum)) {
            cout << "\nClient with [" << AccNum << "] does not exist. Enter again: ";
            cin >> AccNum;
        }

        BankClient Client = BankClient::Find(AccNum); 
        Client.Print();

        double Amount = 0;
        cout << "\nPlease enter deposit amount: ";
        cin >> Amount;

        char Answer = 'n';
        cout << "\nAre you sure you want to perform this transaction? (y/n): ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y') 
        {
            
            Client.Deposit(Amount);
            cout << "\nAmount Deposited Successfully. New Balance is: " << Client.GetBalance(); 
        }
    }

    static void _ShowWithdrawScreen() {
        MainScreen::Mainscreen("Withdraw Screen");
        string AccNum;
        cout << "\nPlease Enter Account Number: ";
        cin >> AccNum;

        while (!BankClient::IsClientExist(AccNum)) {
            cout << "\nClient not found. Enter again: ";
            cin >> AccNum;
        }

        BankClient Client = BankClient::Find(AccNum);
        Client.Print();

        double Amount = 0;
        cout << "\nPlease enter withdraw amount: ";
        cin >> Amount;

        while (Amount > Client.GetBalance()) 
        {
            cout << "\nAmount Exceeds the available balance, your balance is: " << Client.GetBalance();
            cout << "\nPlease enter another amount: ";
            cin >> Amount;
        }

        char Answer = 'n';
        cout << "\nAre you sure you want to perform this transaction? (y/n): ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y') {
            Client.Withdraw(Amount);
            cout << "\nAmount Withdrawn Successfully. New Balance is: " << Client.GetBalance() ;
        }
    }

    static void _ShowTotalBalances() {
        vector<BankClient> vClients = BankClient::GetClientsList();
        MainScreen::Mainscreen("Total Balances Screen (" + to_string(vClients.size()) + ") Client(s)");

        cout << "\n| " << left << setw(15) << "Account Number";
        cout << "| " << left << setw(20) << "Client Name";
        cout << "| " << left << setw(12) << "Balance";
        cout << "\n--------------------------------------------------------------\n";

        double TotalBalances = BankClient::GetTotalBalances(); 

        if (vClients.empty()) cout << "\t\tNo Clients Available!";
        else {
            for (BankClient& C : vClients) {
                cout << "| " << setw(15) << left << C.Getaccountnumber();  
                cout << "| " << setw(20) << left << C.GetName();
                cout << "| " << setw(12) << left << C.GetBalance() << endl;
            }
        }
        cout << "--------------------------------------------------------------\n";
        cout << "\t\tTotal Balances = " << TotalBalances << endl;
    }

public:
    static void ShowTransectionsMenu() {
        bool Exit = false;
        while (!Exit) {
            short choice; 
            system("cls");
            MainScreen::Mainscreen("Transactions Menu");
            cout << "\n[1] Deposit\n[2] Withdraw\n[3] Total Balances\n[4] Main Menu\n";
            cin >> choice; 
            switch (choice) {
            case 1:
                system("cls"); _ShowDepositScreen(); break;
            case 2:
                system("cls"); _ShowWithdrawScreen(); break;
            case 3:
                system("cls"); _ShowTotalBalances(); break;
            case 4: 
                Exit = true; break;
            }
            if (!Exit) {
                cout << "\n\nPress any key to return to Transactions Menu...";
                system("pause>0");
            }
        }
    }
};