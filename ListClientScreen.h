#pragma once
#include "BankClient.h"
#include "MainScreen.h" 
#include <vector>
#include <iostream> 
#include <iomanip>

class ListClientScreen {
private:
    static void _PrintClientRow(BankClient Client) {
        cout << "| " << setw(15) << left << Client.Getaccountnumber();
        cout << "| " << setw(20) << left << Client.name;
        cout << "| " << setw(12) << left << Client.Phone;
        cout << "| " << setw(25) << left << Client.email;
        cout << "| " << setw(12) << left << Client.Balance;
    }

public:
    static void ShowClientsList() {
        vector<BankClient> vClients = BankClient::GetClientsList();

        system("cls");
        MainScreen::Mainscreen("CLIENT LIST SCREEN (" + to_string(vClients.size()) + ") Client(s)");

        cout << "\n| " << left << setw(15) << "Account Num";
        cout << "| " << left << setw(20) << "Client Name";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(25) << "Email";
        cout << "| " << left << setw(12) << "Balance";
        cout << "\n----------------------------------------------------------------------------------------------\n";

        if (vClients.empty()) {
            cout << "\n\t\t\t\tNo Clients Available In the System!\n";
        }
        else {
            for (BankClient& Client : vClients) {
                _PrintClientRow(Client);
                cout << endl;
            }
        }
        cout << "----------------------------------------------------------------------------------------------\n";
    }
};