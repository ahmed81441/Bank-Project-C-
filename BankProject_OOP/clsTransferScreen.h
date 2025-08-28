#pragma once
#include <iostream>
#include <iomanip>
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
#include "clsMainMenuScreen.h"
#include "clsScreen.h"
using namespace std;
class clsTransferScreen : clsScreen 
{
private:

	static string ReadAccountNumber() {
		string AccountNumber;
		AccountNumber = clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExist(AccountNumber)) {
			cout << "Client Is NOT Exist, Please Enter a Valid Account Number: ";
			cin >> AccountNumber;
		}
		return AccountNumber;
	}
	static void PrintClientRecordBalanceLine(clsBankClient Client)
	{
		cout << "------------------------------\n";
		cout << "Account Number: " << Client.GetAccountNumber() << "\n";
		cout << "Name: " << Client.GetFullName() << "\n";
		cout << "Balance: " << Client.Balance << "\n\n";
		cout << "------------------------------\n";
	}



public:
	static void TransferScreen() {

		ShowScreenHeader("\t\tTransfer Screen.");
		string AccountNumber1, AccountNumber2;
		cout << "Please Enter Account Number To Transfer From: ";
		AccountNumber1 = ReadAccountNumber();
		clsBankClient Client1 = clsBankClient::Find(AccountNumber1);
		cout << "Client Card: \n";
		PrintClientRecordBalanceLine(Client1);

		cout << "Please Enter Account Number To Transfer To: ";
		AccountNumber2 = ReadAccountNumber();
		clsBankClient Client2 = clsBankClient::Find(AccountNumber2);
		cout << "Client Card: \n";
		PrintClientRecordBalanceLine(Client2);

		float Amount;
		cout << "Please Enter Amount To Transfer Less Than " << Client1.Balance << " :";
		cin >> Amount;
		while (!Client1.Transfer(Amount, Client2))
		{
			cout << "This Amount Greater than " << Client1.GetFullName() << " Balance.\n";
			cout << "Please Enter Amount To Transfer Less Than " << Client1.Balance << " :";
			cin >> Amount;
		}
		
		
		cout << "\n\nTransfer was Successfulled Done :)\n";
		
		cout << "Client1 Card After Transfer: \n";
		PrintClientRecordBalanceLine(Client1);
		
		cout << "Client2 Card After Transfer: \n";
		PrintClientRecordBalanceLine(Client2);
	}



};

