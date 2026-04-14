#pragma once
#include<iostream>
#include"BankClient.h"
#include"MainScreen.h" 
using namespace std;
class DeleteClientScreen : public MainScreen
{
private : 
	
	 
public :
	static  void DeleteClient() 
	{
		 string accnum;
		MainScreen::Mainscreen("Delete Screen");
		cout << "\n\n\n\n";
		cout << "write the account number you wanna delete \n"; 
		cin >> accnum;  
		BankClient ClientToDelete = BankClient::Find(accnum) ;
		if (ClientToDelete.GetMode() == BankClient::EmptyMode)
		{
			cout << "this number is not Existe Press anythink to Get back \n";
			system("pause>0");
			return;
		} 

		if (BankClient::Delete(ClientToDelete)) 
			cout << "Client Delete successfully \n"; 
		else
			cout << "Client Not Deleted \n"; 


		
	}
 
};

