#pragma once
#include <iostream>
using namespace std;
#include "clsBankClient.h"
#include <iomanip>
#include "clsScreen.h"

class clsTransferLogScreen :clsScreen
{

private:

	static void PrintOneLineTransferLog(clsBankClient::stTransferLogRecord Line) {
		cout << "| " << left << setw(30) << Line.DateTime;
		cout << "| " << left << setw(10) << Line.SourceAccountNumber;
		cout << "| " << left << setw(10) << Line.DestenationAccountNumber;
		cout << "| " << left << setw(10) << Line.Amount;
		cout << "| " << left << setw(10) << Line.srcBalanceAfter;
		cout << "| " << left << setw(10) << Line.desBalanceAfter;
		cout << "| " << left << setw(10) << Line.Username;

	}
public:
	static void PrintClientsData() {
		clsScreen::ShowScreenHeader("\t\tTransfer Log Screen");
		vector <clsBankClient::stTransferLogRecord> vClients = clsBankClient::LoadTransferLogFile();
		cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
		cout << "\n_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		cout << "| " << left << setw(30) << "Date / Time";
		cout << "| " << left << setw(10) << "s.Acc";
		cout << "| " << left << setw(10) << "d.Acc";
		cout << "| " << left << setw(10) << "Amount";
		cout << "| " << left << setw(10) << "s.Balance";
		cout << "| " << left << setw(10) << "d.Balance";
		cout << "| " << left << setw(10) << "User";

		cout << "\n_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		if (vClients.size() == 0)
			cout << "\t\t\t\tNo Data Available In the System!\n\n";
		else
		{
			for (clsBankClient::stTransferLogRecord& i : vClients)
			{
				PrintOneLineTransferLog(i);
				cout << "\n";
			}
		}
		cout << "\n\n";
	}
};

