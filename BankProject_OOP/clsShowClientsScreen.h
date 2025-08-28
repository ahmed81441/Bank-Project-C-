#pragma once
#include <iostream>
using namespace std;
#include "clsBankClient.h"
#include <iomanip>
#include "clsScreen.h"

class clsShowClientsScreen
{
private:

	static void PrintOneClientData(clsBankClient Client) {
		cout << "| " << left << setw(15) << Client.GetAccountNumber();
		cout << "| " << left << setw(20) << Client.GetFullName();
		cout << "| " << left << setw(20) << Client.Email;
		cout << "| " << left << setw(12) << Client.PhoneNumber;
		cout << "| " << left << setw(10) << Client.PINCode;
		cout << "| " << left << setw(12) << Client.Balance;
	}
public:
	static void PrintClientsData() {
		clsScreen::ShowScreenHeader("Clients List Screen");
		vector <clsBankClient> vClients = clsBankClient::ClientsData();
		cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
		cout << "\n_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		cout << "| " << left << setw(15) << "Accout Number";
		cout << "| " << left << setw(20) << "Client Name";
		cout << "| " << left << setw(20) << "Email";
		cout << "| " << left << setw(12) << "Phone";
		cout << "| " << left << setw(10) << "Pin Code";
		cout << "| " << left << setw(12) << "Balance";
		cout << "\n_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		if (vClients.size() == 0)
			cout << "\t\t\t\tNo Clients Available In the System!";
		else
		{
			for (clsBankClient& i : vClients)
			{
				PrintOneClientData(i);
				cout << "\n";
			}
		}
	}
};

