#pragma once
#include <iostream>
using namespace std;
#include "clsBankClient.h"
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h" 
class clsDeleteUserScreen : public clsScreen
{

private:
	static void _PrintUser(clsUser User)
	{
		cout << "\nUser Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << User.FristName;
		cout << "\nLastName    : " << User.LastName;
		cout << "\nFull Name   : " << User.GetFullName();
		cout << "\nEmail       : " << User.Email;
		cout << "\nPhone       : " << User.PhoneNumber;
		cout << "\nUser Name   : " << User.Username;
		cout << "\nPassword    : " << User.Password;
		cout << "\nPermissions : " << User.Permessions;
		cout << "\n___________________\n";

	}



public:

	static void DeleteUser() {

		ShowScreenHeader("\t\tDelete User Screen");
		string Username;
		cout << "Please Enter a Username: ";
		Username = clsInputValidate::ReadString();
		while (!clsUser::IsUserExist(Username)) {
			cout << "User is NOT Exist, Please Enter a New Username: ";
			Username = clsInputValidate::ReadString();
		}
		clsUser User = clsUser::Find(Username);
		_PrintUser(User);
		char Choice = 'n';
		cout << "Are You Sure To Delete This User (y/n) ? ";
		cin >> Choice;
		if (Choice == 'y' || Choice == 'Y')
		{
			User.Delete();
			cout << "User Deleted Successfully :)\n";
			_PrintUser(User);
		}
		else
		{
			cout << "User Is Not Deleted !\n";
		}
	}

};

