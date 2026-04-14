#pragma once
#include<iostream>
#include"BankClient.h" 
#include"MainScreen.h" 
class UpdateClientScreen :public MainScreen 
{
private : 
	
public : 
	 static void UpdateClient()
	{ 
		string accnum;
		MainScreen::Mainscreen("Update Client Screen");
		cout << "\n\n\n\n";

		cout << "write the account number you wanna Update\n";
		cin >> accnum;   
		BankClient ClientToUpdate = BankClient::Find(accnum); 
		if (ClientToUpdate.GetMode() == BankClient::EmptyMode)
		{
			cout << "this number is not Existe Press anythink to Get back \n";
			system("pause>0"); 
			return;
		} 
		char answer = 'n';
		cout << "\nDo you want to update Name? (y/n): ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y') {
			cout << "Enter new Name: ";
			string name;
			cin >> name;
			ClientToUpdate.SetName(name);
		}

		cout << "Do you want to update Email? (y/n): ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y') {
			cout << "Enter new Email: ";
			string email;
			cin >> email;
			ClientToUpdate.SetEamil(email);
		}

		cout << "Do you want to update Phone? (y/n): ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y') {
			cout << "Enter new Phone: ";
			string Phone;
			cin >> Phone;
			ClientToUpdate.SetPhone(Phone);
		}

		cout << "Do you want to update Balance? (y/n): ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
		{
			cout << "Enter new Balance: ";
			float Balance;
			cin >> Balance;
			ClientToUpdate.SetBalance(Balance);
			while (ClientToUpdate.Balance < 0) {
				cout << "Invalid balance! Enter again: ";
				cin >> Balance;
				ClientToUpdate.SetBalance(Balance);
			}
		} 
			if (ClientToUpdate.Update())
				cout << "Client Updated successfully \n";
			else
				cout << "Client Not Updated \n";

	}
};
