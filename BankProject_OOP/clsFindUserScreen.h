#pragma once
#include <iostream>
using namespace std;
#include "clsBankClient.h"
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h" 
class clsFindUserScreen  : public clsScreen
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

	static void FindUser() {

		ShowScreenHeader("\t\Find User Screen");

		string Username;
		cout << "Please Enter a Username: ";
		Username = clsInputValidate::ReadString();
		while (!clsUser::IsUserExist(Username)) {
			cout << "This User Is NOT Exist, Please Enter a New Username: ";
			Username = clsInputValidate::ReadString();
		}
		clsUser User = clsUser::Find(Username);
		_PrintUser(User);
	}


};

