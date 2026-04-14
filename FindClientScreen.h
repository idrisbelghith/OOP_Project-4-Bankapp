#pragma once
#include<iostream>
#include"BankClient.h" 
#include"MainScreen.h"
class FindClientScreen : public MainScreen  
{
public : 
	
	static  void FindClient()   
	{
		string accnum; 
		MainScreen::Mainscreen("Find Client Screen ");
		cout << "\n\n\n\n";
		cout << "Write the account Number you looking For \n"; 
		cin>> accnum ;      
		BankClient Client = BankClient::Find(accnum);
		if (Client.GetMode() == BankClient::EmptyMode)
			cout << "there is No Client with this Account Number \n";
		else
		{
			cout << "client found successfully \n \n"; 
			cout << "Client Card: \n"; 
			Client.Print(); 
		}
	}
};

