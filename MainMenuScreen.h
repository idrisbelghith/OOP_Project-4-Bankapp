#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "MainScreen.h"
#include "BankClient.h" 
#include "AddClientScreen.h"
#include "DeleteClientScreen.h"
#include "FindClientScreen.h"
#include "UpdateClientScreen.h"
#include "ListClientScreen.h" 
#include "BankUser.h" 
#include "UserMenu.h" 
#include"TransectionScreen.h"

using namespace std;

class MainMenuScreen : public MainScreen
{
public:
    static void Menu()
    {
        while (true)
        {
            system("cls");
            MainScreen::Mainscreen("Main System");
            cout << "\n[1] Login\n";
            cout << "[2] Exit Program\n";
            cout << "\nChoice: ";
            short MainChoice;
            cin >> MainChoice;

            if (MainChoice == 2) break;
            if (MainChoice != 1) continue;
            vector<BankUser> vUser = BankUser::GetUsersList();
            string user, pass;
            short cntr = 0;
            bool finduser = false;
            bool passwordcheck = false;
            BankUser Buser;

            do {
                system("cls");
                MainScreen::Mainscreen("Login Screen");
                if (!finduser) {
                    cout << "\nUser name: "; cin >> user;
                    for (BankUser& u : vUser) {
                        if (u.Getusername() == user) {
                            finduser = true;
                            Buser = u;
                            cntr = 0;
                            break;
                        }
                    }
                }

                if (!finduser) {
                    cntr++;
                    cout << "User not found! Attempts left: " << 3 - cntr << "\n";
                    system("pause>0");
                }
                else {
                    cout << "Password: "; cin >> pass;
                    if (Buser.GetPassword() == pass) {
                        passwordcheck = true;
                        break;
                    }
                    else {
                        cntr++;
                        cout << "Wrong Password! Attempts left: " << 3 - cntr << "\n";
                        system("pause>0");
                    }
                }
            } while (cntr < 3);

            if (!passwordcheck) {
                cout << "\nLogin Failed!\n";
                system("pause>0");
                continue;
            }

            bool Save = false;
            bool Logout = false;
            while (!Logout) {
                system("cls");
                MainScreen::Mainscreen("Main Menu");
                cout << "[0] List Clients\n[1] Find Client\n[2] Add Client\n[3] Delete Client\n";
                cout << "[4] Update Client\n[5] Save\n[6] User Menu\n[7] Transactions\n[8] Logout\n";
                short choice; cin >> choice;

                switch (choice) {
                case 0:
                    if (Buser.GetPermission() & 1 || Buser.GetPermission() == -1) {
                        system("cls");
                        ListClientScreen::ShowClientsList();
                    }
                    else cout << "No Permission!\n";
                    break;
                case 1:
                    if (Buser.GetPermission() & 2 || Buser.GetPermission() == -1) {
                        system("cls");
                        FindClientScreen::FindClient();
                    }
                    else cout << "No Permission!\n";
                    break;
                case 2:
                    if (Buser.GetPermission() & 4 || Buser.GetPermission() == -1) {
                        system("cls"); 
                        Save = true; 
                        AddClientScreen::AddNewClient();
                    }
                    else cout << "No Permission!\n";
                    break;
                case 3:
                    if (Buser.GetPermission() & 8 || Buser.GetPermission() == -1) {
                        system("cls"); Save = true; DeleteClientScreen::DeleteClient();
                    }
                    else cout << "No Permission!\n";
                    break;
                case 4:
                    if (Buser.GetPermission() & 16 || Buser.GetPermission() == -1) {
                        system("cls"); 
                        Save = true; 
                        UpdateClientScreen::UpdateClient();
                    }
                    else cout << "No Permission!\n";
                    break;
                case 5:
                    system("cls"); 
                    BankClient::_SaveAllToDisk();
                    cout << "Saved Successfully!\n";
                    break;
                case 6:
                    if (Buser.GetPermission() & 64 || Buser.GetPermission() == -1) {
                        system("cls"); UserMenu::UMenu();
                    }
                    else cout << "No Permission!\n";
                    break;
                case 7:
                    if (Buser.GetPermission() & 128 || Buser.GetPermission() == -1) {
                        system("cls"); 
                        TransectionScreen::ShowTransectionsMenu(); 
                    }
                    else cout << "No Permission!\n";
                    break;
                case 8:
                    if (Save) BankClient::_SaveAllToDisk();
                    Logout = true;
                    break;
                default:
                    cout << "Invalid Choice!\n";
                    break;
                }
                if (!Logout) 
                { cout << "\nPress any key..."; 
                system("pause>0"); 
                }
            }
        }
    }
};