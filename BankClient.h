#pragma once
#include<iostream>
#include<vector>
#include<string>
#include<fstream> 
using namespace std; 

class BankClient
{
public : 
enum enMode { EmptyMode = 0, UpdateMode = 1, AddMode = 2, DeleteMode = 3 };
private : 
	string _name; 
	string _email;
	string _phone; 
	string _accountnumber; 
	float _balance; 
	enMode _Mode; 
	static vector<BankClient> _allBankClients;


	static BankClient GetEmptyObject()
	{
		return  BankClient(BankClient::EmptyMode, "", "", "", "", 0);
	}

	static BankClient _convertLineToObject(string line, string sup = "#//#")
	{
		vector <string> vClientData = _Splite(line, sup);
		if (vClientData.size() != 5)
			return GetEmptyObject();
		BankClient Client(BankClient::AddMode, vClientData[0], vClientData[1], vClientData[2], vClientData[3], stof(vClientData[4]));
		return Client;
	}

	static string _ConvertClientToLine(BankClient& Client, string sup = "#//#")
	{
		string line = "";
		line += Client.name + sup;
		line += Client.email + sup;
		line += Client.Phone + sup;
		line += Client.Getaccountnumber() + sup;
		line += to_string(Client.Balance);
		return line;
	}

	static void _LoadallClientinVector(vector <BankClient>& allclientsvector )
	{
		fstream Myfile; 
		Myfile.open("Clients.txt", ios::in);
		if (Myfile.is_open())
		{
			string line;
			while (getline(Myfile, line))
			{
				BankClient Client = _convertLineToObject(line);
				allclientsvector.push_back(Client);
			}
		}
	}

public : 

	static vector<string> _Splite(string line, string sup)
	{
		vector <string> vString;
		size_t  pose = 0;
		string sword;
		while ((pose = line.find(sup)) != string::npos)
		{
			sword = line.substr(0, pose);
			vString.push_back(sword);
			line.erase(0, pose + sup.length());
		}

		if (line != "")
		{
			vString.push_back(line);
		}
		return vString;

	}

	static void _SaveAllToDisk()
	{
		fstream Myfile;
		Myfile.open("Clients.txt", ios::out); 
		if (Myfile.is_open())
		{
			for (BankClient& c : _allBankClients)
			{
				string line = _ConvertClientToLine(c);

				{
					Myfile << line << endl;
				}


			}
			Myfile.close();
		}
		else
		{
			cout << "Error opening file!\n";
		}
	}

	BankClient(enMode Mode, string name, string email, string phone, string accountnum, float balance)
	{
		this->_Mode = Mode; 
		this->_name = name; 
		this->_email = email; 
		this->_phone = phone; 
		this->_accountnumber = accountnum; 
		this->_balance = balance; 
	}

	void SetName(string name)
	{
		_name = name; 
	}

	string GetName()
	{
		return _name; 
	}

	__declspec(property(get = GetName, put = SetName)) string name;


	void SetEamil(string email)
	{
		this->_email = email; 
	}

	string GetEmail()
	{
		return this->_email; 
	}

	__declspec(property(get = GetEmail, put = SetEamil)) string email; 


	void SetPhone(string phone)
	{
		this->_phone = phone;
	}

	string GetPhone()
	{
		return _phone; 
	}

	__declspec(property(get = GetPhone, put = SetPhone)) string Phone; 


	string Getaccountnumber()
	{
		return _accountnumber; 
	}

	
	void SetBalance(float Balance)
	{
		_balance = Balance; 
	}

	float GetBalance()
	{
		return _balance; 
	}

	__declspec(property(get = GetBalance, put = SetBalance)) float Balance ;

	BankClient::enMode GetMode()  
	{
		return _Mode; 
	}


	static void LoadDataFromDisk()
		{
		 _allBankClients.clear(); 
		 _LoadallClientinVector(_allBankClients); 
		}


	static bool  Add(BankClient NewClient)  
	{
		if (NewClient.GetMode() == EmptyMode)
			return false; 
		else
		{
			NewClient.SaveClient(); 
			return true; 
		}
		  
	}

	static BankClient Find(string code)
	{
		

		for (BankClient& c : _allBankClients)
		{
			if (c.Getaccountnumber() == code)
			{
				return c;
			}
		}
		BankClient Client = GetEmptyObject();
		return Client;


	}

	 void   SaveClient()
	{
		if (this->GetMode() == enMode::AddMode|| this->GetMode() == enMode::UpdateMode ) 
		{
			_allBankClients.push_back(*this);  
	    }
		 
	}

	static  bool IsClientExist(string accnum) 
	{
		BankClient Client = Find(accnum);   
		if (Client.GetMode() == BankClient::EmptyMode)
			return false;
		else
			return true;
	}


	static bool Delete(BankClient& ClientToDelete)
	{

		Find(ClientToDelete.Getaccountnumber()); 
		if (ClientToDelete.GetMode() == EmptyMode) 
		{
			return false;
		}
		for (auto it = _allBankClients.begin(); it != _allBankClients.end(); )
		{
			if (it->Getaccountnumber() == ClientToDelete.Getaccountnumber())
			{
				_allBankClients.erase(it);
				break;
			}
			else
				it++;


		}
		return true;

	}


	bool Update()
	{
		Find(this->Getaccountnumber()); 
		if (this->GetMode() == EmptyMode) 
		{
			return false;
		}

		for (BankClient& C : _allBankClients)
		{
			if (C.Getaccountnumber() == this->Getaccountnumber())
			{

				C = *this ;  
				break;
			}

		}
		return true;
	}

	void Deposit(double Amount)
	{
		_balance += Amount;
		this->SaveClient(); 
	}

	bool Withdraw(double Amount)
	{
		if (Amount > _balance)
		{
			return false; 
		}
		else
		{
			_balance -= Amount;
			this->SaveClient(); 
			return true;
		}
	}

	static vector <BankClient>  GetClientsList()  
	{
		return _allBankClients; 
	}

	static double GetTotalBalances()
	{
		vector <BankClient> vClients = BankClient::GetClientsList();
		double TotalBalances = 0;

		for (BankClient& Client : vClients)
		{
			TotalBalances += Client.GetBalance(); 
		}

		return TotalBalances;
	}

	void Print()
	{
		
			cout << "\nClient Card:";
			cout << "\n___________________";
			cout << "\n Name: " << this->name; 
			cout << "\nEmail       : " << this->email;
			cout << "\nPhone       : " << this->Phone;
			cout << "\naccount number     : " << this->Getaccountnumber();
			cout << "\nBalance     : " << this->Balance;
			cout << "\n___________________\n";
		
	}

};

