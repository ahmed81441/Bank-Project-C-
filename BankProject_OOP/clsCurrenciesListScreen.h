#pragma once
#include <iostream>
using namespace std;
#include "clsScreen.h"
#include <iomanip>
#include "clsCurrency.h"
class clsCurrenciesListScreen
{
private:

	static void PrintOneCurrency(clsCurrency Currency){
		cout << setw(8) << left << "" << "| " << left << setw(35) << Currency.Country();
		cout << "| " << left << setw(10) << Currency.CurrencyCode();
		cout << "| " << left << setw(35) << Currency.CurrencyName();
		cout << "| " << left << setw(20) << Currency.Rate();
	
	}

public:

	static void ShowCurrenciesList() {
		clsScreen::ShowScreenHeader("\t\Currencies List  Screen");
		vector <clsCurrency> vCurrencies = clsCurrency::GetCurrenciesList();
		cout << "\n\t\t\t\t\tUsers List (" << vCurrencies.size() << ") Currency(ies).";

		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "______________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(35) << "Country";
		cout << "| " << left << setw(10) << "Code";
		cout << "| " << left << setw(35) << "Name";
		cout << "| " << left << setw(20) << "Rate/(1$)";
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "______________________________________________\n" << endl;


		if (vCurrencies.size() == 0)
			cout << "\t\t\t\tNo Currencies Available In the System!";
		else
		{
			for (clsCurrency& i : vCurrencies)
			{
				PrintOneCurrency(i);
				cout << "\n";
			}
		}
	}
};

