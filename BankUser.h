#pragma once
#include<iostream> 
#include<string> 
#include<vector> 
#include"BankClient.h" 
using namespace std; 
class BankUser
{
public :
	enum enMode { EmptyMode = 0, UpdateMode = 1, AddMode = 2, DeleteMode = 3 }; 
private:
	enMode _Mode;  
	string name; 
	string username; 
	string Password; 
	int Permission; 
	static vector <BankUser> _allBankUsers; 

	static BankUser GetEmptyObject()
	{
		return  BankUser(BankUser::EmptyMode, "", "", "", 0 );  
	}

	static BankUser _convertLineToObject(string line, string sup = "#//#")
	{
		vector <string> vClientData = BankClient::_Splite(line, sup); 
		if (vClientData.size() != 4)
			return GetEmptyObject();
		BankUser User (BankUser::AddMode, vClientData[0], vClientData[1], vClientData[2], stoi(vClientData[3]));
		return User ;
	}

	static string _ConvertUserToLine(BankUser &user, string sup = "#//#")
	{
		string line = "";
		line += user.name + sup;
		line += user.Getusername() + sup; 
		line += user.Password + sup; 
		line += to_string(user.Permission);  
		return line;
	}

	static void _LoadallUserinVector(vector <BankUser>& allusersvector)
	{
		fstream Myfile;
		Myfile.open("Users.txt", ios::in);
		if (Myfile.is_open()) 
		{
			string line;
			while (getline(Myfile, line))
			{
				BankUser User = _convertLineToObject(line);
				allusersvector.push_back(User);
			} 
		}
	}



public : 
	BankUser()
	{

	}


	BankUser(enMode Mode ,string name, string username, string Password, int Permission)
	{
		this->_Mode = Mode; 
		this->name = name; 
		this->username = username; 
		this->Password = Password; 
		this->Permission = Permission; 
	}

	static void _SaveAllToDisk()
	{
		fstream Myfile;
		Myfile.open("Users.txt", ios::out);
		if (Myfile.is_open())
		{
			for (BankUser& c : _allBankUsers) 
			{
				string line = _ConvertUserToLine(c); 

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

	void SetName(string name)
	{
		this->name = name;
	}

	string GetName()
	{
		return name;
	}


	string Getusername()
	{
		return username; 
	}

	
	int GetPermission()
	{
		return Permission; 
	}

	void setPassword(string pass)
	{
		this->Password = pass; 
	}

	string GetPassword()
	{
		return Password; 
	}

	void setPermission(int Per)
	{
		this->Permission = Per; 

	}


	int  getPermission()
	{
		return Permission ;
	}


	static void LoadDataFromDisk()
	{
		_allBankUsers.clear();
		_LoadallUserinVector(_allBankUsers); 
	}

	enMode GetMode()

	{
		return this->_Mode; 
	}

	static bool  Add(BankUser NewUser ) 
	{
		if (NewUser.GetMode() == EmptyMode)
			return false;
		else
		{
			NewUser.SaveUser(); 
			return true;
		}

	}


	static BankUser Find(string code) 
	{
		for (BankUser & c : _allBankUsers) 
		{
			if (c.Getusername() == code)
			{
				return c;
			}
		}
		BankUser User  = GetEmptyObject();
		return User ; 

	}


	static bool Delete(BankUser UserToDelete )
	{
		Find(UserToDelete.Getusername()); 
		if (UserToDelete.GetMode() == EmptyMode)
		{
			return false;
		}
		for (auto it = _allBankUsers.begin(); it != _allBankUsers.end(); ) 
		{
			if (it->Getusername() == UserToDelete.Getusername())
			{
				_allBankUsers.erase(it); 
				break;
			}
			else
				it++;


		}
		return true;

	}

	bool Update()
	{
		Find(this->Getusername());
		if (this->GetMode() == EmptyMode)
		{
			return false;
		}

		for (BankUser& C : _allBankUsers) 
		{
			if (C.Getusername() == this->Getusername()) 
			{

				C = *this;
				break;
			}

		}
		return true;
	}


	void   SaveUser()
	{
		if (this->GetMode() == enMode::AddMode || this->GetMode() == enMode::UpdateMode)
		{ 
			_allBankUsers.push_back(*this);
		}

	}

	static vector <BankUser>  GetUsersList()
	{
		return _allBankUsers;    
	}



	void Print()
	{
		cout << "\nUser Card:";
		cout << "\n___________________";
		cout << "\nName   : " << this->name;
		cout << "\nUserName      : " << this->username;
		cout << "\nPassword     : " << this->Password;
		cout << "\nPermission   : " << this->Permission;
		cout << "\n___________________\n";
	}     
};

