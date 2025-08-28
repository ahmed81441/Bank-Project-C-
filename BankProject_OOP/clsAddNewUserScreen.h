#pragma once
#include <iostream>
using namespace std;
#include "clsBankClient.h"
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h" 
class clsAddNewUserScreen :clsScreen
{
private:

	static clsUser _ReadUserInfo(string Username) {
		clsUser User = clsUser::GetNewUserObject(Username);
		cout << "Frist Name: ";
		User.FristName = clsInputValidate::ReadString();
		cout << "Last Name: ";
		User.LastName = clsInputValidate::ReadString();
		cout << "Email: ";
		User.Email = clsInputValidate::ReadString();
		cout << "Phone: ";
		User.PhoneNumber = clsInputValidate::ReadString();
		cout << "Password: ";
		User.Password = clsInputValidate::ReadString();
		cout << "Permessions: ";
		User.Permessions = _ReadPermessionsToSet();
		return User;
	}
	static int _ReadPermessionsToSet() {
		int Permession = 0;
		char Choice = 'n';
		cout << "Do You Want To Give Him Full Access? Y - N\n";
		cin >> Choice;
		if (Choice == 'y' || Choice == 'Y')
		{
			return -1;
		}
		cout << "\nDo you want to give access to : \n ";

		cout << "\nShow Client List? y/n? ";
		cin >> Choice;
		if (Choice == 'y' || Choice == 'Y')
		{
			Permession += clsUser::enPermessions::pListClient;
		}
		cout << "\nDo you want to give access to : \n ";

		cout << "\nAdd New Client? y/n? ";
		cin >> Choice;
		if (Choice == 'y' || Choice == 'Y')
		{
			Permession += clsUser::enPermessions::pAddNewClient;
		}
		cout << "\nDo you want to give access to : \n ";

		cout << "\nDelete Client? y/n? ";
		cin >> Choice;
		if (Choice == 'y' || Choice == 'Y')
		{
			Permession += clsUser::enPermessions::pDeleteClient;
		}
		cout << "\nDo you want to give access to : \n ";

		cout << "\nUpdate Clients? y/n? ";
		cin >> Choice;
		if (Choice == 'y' || Choice == 'Y')
		{
			Permession += clsUser::enPermessions::pUpdateClient;
		}
		cout << "\nDo you want to give access to : \n ";

		cout << "\nFind Client? y/n? ";
		cin >> Choice;
		if (Choice == 'y' || Choice == 'Y')
		{
			Permession += clsUser::enPermessions::pFindClient;
		}
		cout << "\nDo you want to give access to : \n ";

		cout << "\nTransactions? y/n? ";
		cin >> Choice;
		if (Choice == 'y' || Choice == 'Y')
		{
			Permession += clsUser::enPermessions::pTransactions;
		}
		cout << "\nDo you want to give access to : \n ";

		cout << "\nManage Users? y/n? ";
		cin >> Choice;
		if (Choice == 'y' || Choice == 'Y')
		{
			Permession += clsUser::enPermessions::pManageUsers;
		}
		cout << "\nShow Login Register? y/n? ";
		cin >> Choice;
		if (Choice == 'y' || Choice == 'Y')
		{
			Permession += clsUser::enPermessions::pLoginInfo;
		}
		cout << "\nCurrency Exchange? y/n? ";
		cin >> Choice;
		if (Choice == 'y' || Choice == 'Y')
		{
			Permession += clsUser::enPermessions::pCurrencyExchange;
		}



		return Permession;
	}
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

	static void AddNewUser() {
		ShowScreenHeader("\t\tAdd User Screen");

		string Username;
		cout << "Please Enter a Username: ";
		Username = clsInputValidate::ReadString();
		while (clsUser::IsUserExist(Username)) {
			cout << "This User Already Exist, Please Enter a New Username: ";
			Username = clsInputValidate::ReadString(); 
		}
		clsUser User = _ReadUserInfo(Username);
		clsUser::enSaveResults Results = User.Save();
		switch (Results)
		{
		case clsUser::svSuccessed:
			cout << "User Added Successfully :)\n";
			_PrintUser(User);
			break;
		case clsUser::svFailedEmptyObject:
			cout << "Operation is Failed,Opject is Empty :( !!\n";
			break;
		case clsUser::svFailedClientExist:
			cout << "Operation is Failed,User is Already Existed :( !!\n";
			break;
		default:
			break;
		}
	}

};

