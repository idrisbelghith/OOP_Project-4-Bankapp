#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include "BankUser.h" 
#include "MainScreen.h" 

using namespace std;

class UserMenu
{
private:
    static void _PrintUsersRow(BankUser User) {
        cout << "| " << setw(15) << left << User.Getusername();
        cout << "| " << setw(20) << left << User.GetName();
        cout << "| " << setw(12) << left << User.GetPassword();
        cout << "| " << setw(10) << left << User.GetPermission();
    }

    static int _ReadPermissionsToSet() {
        int Permissions = 0;
        char Answer = 'n';

        cout << "\nDo you want to give full access? (y/n): ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y') return -1;

        cout << "\nDo you want to give access to: \n";

        cout << "Show Client List? (y/n): ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y') Permissions += 1;

        cout << "Find Client? (y/n): ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y') Permissions += 2;

        cout << "Add New Client? (y/n): ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y') Permissions += 4;

        cout << "Delete Client? (y/n): ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y') Permissions += 8;

        cout << "Update Client? (y/n): ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y') Permissions += 16;

        cout << "User Management Menu? (y/n): ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y') Permissions += 64;

        cout << "Transactions Menu? (y/n): ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y') Permissions += 128;

        return Permissions;
    }

    static void _AddNewUser() {
        string UserName = "";
        cout << "\nPlease Enter UserName: ";
        cin >> UserName;

        while (BankUser::Find(UserName).GetMode() != BankUser::EmptyMode) {
            cout << "\nUserName Is Already Used, Choose another one: ";
            cin >> UserName;
        }

        string Name, Password;
        cout << "Enter Name: "; cin >> Name;
        cout << "Enter Password: "; cin >> Password;

        int Permissions = _ReadPermissionsToSet();

        BankUser NewUser(BankUser::AddMode, Name, UserName, Password, Permissions);
        if (BankUser::Add(NewUser)) {
            cout << "\nUser Added Successfully!\n";
        }
    }

    static void _DeleteUser() {
        string UserName = "";
        cout << "\nPlease Enter UserName to Delete: ";
        cin >> UserName;

        BankUser User = BankUser::Find(UserName);
        if (User.GetMode() == BankUser::EmptyMode) {
            cout << "\nUser Not Found!\n";
        }
        else {
            User.Print();
            char Answer = 'n';
            cout << "\nAre you sure you want to delete this user? (y/n): ";
            cin >> Answer;
            if (Answer == 'y' || Answer == 'Y') {
                if (BankUser::Delete(User)) cout << "\nUser Deleted Successfully!\n";
            }
        }
    }

    static void _UpdateUser() {
        string UserName = "";
        cout << "\nPlease Enter UserName to Update: ";
        cin >> UserName;

        BankUser User = BankUser::Find(UserName);
        if (User.GetMode() == BankUser::EmptyMode) {
            cout << "\nUser Not Found!\n";
        }
        else {
            User.Print();
            cout << "Update User Data:\n";
            string Name, Password;
            cout << "Enter Name: "; cin >> Name;
            cout << "Enter Password: "; cin >> Password;
            int Permissions = _ReadPermissionsToSet();

            User.SetName(Name);
            User.setPassword(Password);
            User.setPermission(Permissions);

            if (User.Update()) cout << "\nUser Updated Successfully!\n";
        }
    }

public:
    static void ListeofUser() {
        vector<BankUser> vUsers = BankUser::GetUsersList();
        system("cls");
        MainScreen::Mainscreen("User LIST SCREEN (" + to_string(vUsers.size()) + ") User(s)");
        cout << "\n| " << left << setw(15) << "Username " << "| " << left << setw(20) << "Name" << "| " << left << setw(12) << "Password" << "| " << left << setw(10) << "Permission";
        cout << "\n----------------------------------------------------------------------------------------------\n";
        if (vUsers.empty()) cout << "\n\t\t\t\tNo Users Available!\n";
        else {
            for (BankUser& User : vUsers) {
                _PrintUsersRow(User);
                cout << endl;
            }
        }
        cout << "----------------------------------------------------------------------------------------------\n";
    }

    static void FindUser() {
        string usern;
        cout << "Enter username to find: "; cin >> usern;
        BankUser User = BankUser::Find(usern);
        if (User.GetMode() == BankUser::EmptyMode) cout << "User not found!\n";
        else User.Print();
    }

    static void UMenu() {
        bool Exit = false;
        while (!Exit) {
            system("cls");
            MainScreen::Mainscreen("User Management Screen");
            cout << "\n[0] List Of User\n[1] Find User\n[2] Add New User\n[3] Delete User\n[4] Update User\n[5] Save\n[6] Exit To Main Menu\n";
            cout << "Choice: ";
            short choice; cin >> choice;
            switch (choice) {
            case 0: ListeofUser(); break;
            case 1: FindUser(); break;
            case 2: _AddNewUser(); break;
            case 3: _DeleteUser(); break;
            case 4: _UpdateUser(); break;
            case 5: BankUser::_SaveAllToDisk(); cout << "Saved!\n"; break;
            case 6: Exit = true; break;
            }
            if (!Exit) { cout << "\nPress any key..."; system("pause>0"); }
        }
    }
};