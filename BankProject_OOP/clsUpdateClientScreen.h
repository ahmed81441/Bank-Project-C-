#pragma once
#include <iostream>
#include <iomanip>
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
#include "clsMainMenuScreen.h"
class clsUpdateClientScreen
{

private:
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
	static void UpdateClients() {
		clsScreen::ShowScreenHeader("\t\tUpdate Clients Screen");
		cout << "Please Enter An Account Number: ";
		string AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "This Account Number Is Not Exist, Please Enter Another One: ";
			AccountNumber = clsInputValidate::ReadString();
		}
		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_Print(Client);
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
		default:
			break;
		}



	}

};

