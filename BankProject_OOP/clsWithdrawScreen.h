#pragma once
#pragma once
#include <iostream>
#include "clsScreen.h"
#include <iomanip>
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
#include "clsMainMenuScreen.h"
using namespace std;
class clsWithdrawScreen :public clsScreen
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
	static void WithdrawScreen() {
		clsScreen::ShowScreenHeader("\t\tWithdrawMenu");
		string AccountNumber;
		cout << "Please Enter Account Number: ";
		AccountNumber = clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExist(AccountNumber)) {
			cout << "Account Number: " << AccountNumber << " Is Not Found\n";
			cout << "Please Enter a Valid Account Number: ";
			AccountNumber = clsInputValidate::ReadString();
		}
		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_Print(Client);
		double WithdrawAmount;
		cout << "Please Enter Amount To Withdraw: ";
		WithdrawAmount = clsInputValidate::ReadDblNumber();
		char Choice = 'n';
		cout << "Are You Sure To Withdraw This Amount? (N - Y): ";
		cin >> Choice;
		if (Choice == 'Y' || Choice == 'y')
		{
			if (Client.Withdraw(WithdrawAmount)) {
				cout << "Withdraw Completed Successfully :)\n";
				cout << "Your Balance After Transaction is: " << Client.Balance << endl;
			}
			else
			{
				cout << "This Amount :" << WithdrawAmount << " Greater Than Your Balance : " << Client.Balance << endl;

			}
		}
		
	}
};

