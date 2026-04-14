#include <iostream>
#include<vector>
#include<ctime> 
#include"MainMenuScreen.h" 
using namespace std;  
vector<BankClient> BankClient::_allBankClients;
vector<BankUser> BankUser::_allBankUsers; 

int main()
{

	BankClient::LoadDataFromDisk(); 
	BankUser::LoadDataFromDisk();  
	MainMenuScreen::Menu();    


	return 0;
}