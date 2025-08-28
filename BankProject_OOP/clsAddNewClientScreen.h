#pragma once
#include <iostream>
#include <iomanip>
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
#include "clsMainMenuScreen.h"
using namespace std;
class clsAddNewClientScreen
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
	static void ReadClientInfo(clsBankClient& Client) {
		cout << "Please Enter New Info: \n\n";
		cout << "FristName: ";
		Client.FristName = clsInputValidate::ReadString();
		cout << "LastName: ";
		Client.LastName = clsInputValidate::ReadString();
		cout << "Email: ";
		Client.Email = clsInputValidate::ReadString();
		cout << "Phone: ";
		Client.PhoneNumber = clsInputValidate::ReadString();
		cout << "PINCode: ";
		Client.PINCode = clsInputValidate::ReadString();
		cout << "Balance: ";
		Client.Balance = clsInputValidate::ReadFloatNumber();

	}

public:
	static void AddNewClient() {
		clsScreen::ShowScreenHeader("\t\t Add New Client Screen");

		cout << "Please Enter An Account Number: ";
		string AccountNumber = clsInputValidate::ReadString();

		while (clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "This Account Number Is Already Exist, Please Enter Another One: ";
			AccountNumber = clsInputValidate::ReadString();
		}
		clsBankClient Client = clsBankClient::NewClient(AccountNumber);
		ReadClientInfo(Client);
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
		case clsBankClient::svFailedClientExist:
			cout << "Error In Save Because Client Is Exist Already!\n\b";
			break;
		default:
			break;
		}
	}

};

