#pragma once
#include<iostream>
#include "BankClient.h" 
#include"MainScreen.h"
using namespace std; 
class AddClientScreen :public  MainScreen  
{
private: 
	
public : 
   static void AddNewClient()	{
		MainScreen::Mainscreen ("ADD NEW CLIENT");
		cout << "\n\n\n\n"; 
		cout << "enter account number for your new Client \n"; 
		string accnum; 
		cin >> accnum; 
			if (BankClient::IsClientExist(accnum))   
			{
				cout << "this account number already existe please enter a new num press any thing and try again \n";
				system("pause>0");
				system("cls"); 
				return; 
			}

         
		cout << "enter the name of your new client\n";
		string name;
		cin >> name;
		cout << "enter the phone of your new client \n";
		string phone;
		cin >> phone;
		cout << "enter the email of your new client \n";
		string email;
		cin >> email;
		cout << "enter your client balance \n";
		float balance;
		cin >> balance;
		while (balance < 0)
		{
			cout << "invalid balance, enter again: ";
			cin >> balance;
		}
		BankClient NewClient (BankClient::AddMode, name, email, phone, accnum, balance);   
		if (BankClient::Add(NewClient))  
			cout << "Client Add Successfully \n"; 
		else
			cout << "Client Not Add \n";  
    } 
};

