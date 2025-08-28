#pragma once
#include <iostream>
#include <iomanip>
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
#include "clsMainMenuScreen.h"
using namespace std;
class clsDeleteClientScreen
{
private:
	static void _Print(clsBankClient Client) {

		cout << "-------------------------------\n";
		cout << "\tClient Data\n";
		cout << "-------------------------------\n";
		cout << "Name: " << Client.GetFullName() << "\n";
		cout << "Phone Number: " << Client.GetPhoneNumber() << "\n";
		cout << "Email: " << Client.GetEmail() << "\n";
		cout << "Account Number: " << Client.GetAccountNumber() << "\n";
		cout << "PIN Code: " << Client.PINCode << "\n";
		cout << "Balance: " << Client.Balance << "\n";
		cout << "-------------------------------\n";

	}

public:
	static void DeleteClient() {

		clsScreen::ShowScreenHeader("\t\tDelete Client Screen");

		cout << "Please Enter An Account Number: ";
		string AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "This Account Number Is Not Exist, Please Enter Another One: ";
			AccountNumber = clsInputValidate::ReadString();
		}
		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_Print(Client);
		char Answer = 'n';
		cout << "Are You Sure To Delete This Client Y or N :  ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			if (Client.Delete()) {
				cout << "Client Was Deleted Successfully :)\n";
				_Print(Client);
			}
			else
			{
				cout << "Error In Delete!!\n";
			}
		}

		clsBankClient::enSaveResults SaveResults = Client.Save();
		switch (SaveResults)
		{
		case clsBankClient::svSuccessed:
			cout << "\nUser Updated Successfully :)\n";
			_Print(Client);
			break;
		case clsBankClient::svFailedEmptyObject:
			cout << "Error In Save!\n\b";
			break;
		default:
			break;
		}



	}
};

