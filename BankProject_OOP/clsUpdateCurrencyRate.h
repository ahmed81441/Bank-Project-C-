#pragma once
#include <iostream>
using namespace std;
#include "clsScreen.h"
#include <iomanip>
#include "clsCurrency.h"
#include "clsInputValidate.h"
class clsUpdateCurrencyRate : clsScreen
{
private:

	static void PrintOneCurrencyRecord(clsCurrency Currency) {
		cout << "\n\nCurrency Card: \n";
		cout << "------------------------------------\n";
		cout << "Country: " << Currency.Country() << endl;
		cout << "Code:" << Currency.CurrencyCode() << endl;
		cout << "Name: " << Currency.CurrencyName() << endl;
		cout << "Rate: " << Currency.Rate() << endl;
		cout << "------------------------------------\n";
	}
public:

	static void UpdateCurrencyRateScreen() {
		ShowScreenHeader("Update Currency Rate Screen.");
		cout << "Please Enter a Currency Code: ";
		string CurrencyCode = clsInputValidate::ReadString();
		while (!clsCurrency::IsExist(CurrencyCode))
		{
			cout << "This Currency Is NOT Found :(\n\n";
			cout << "Please Enter a Country Name: ";
			CurrencyCode = clsInputValidate::ReadString();
		}
		clsCurrency Currency = clsCurrency::FindByCurrencyCode(CurrencyCode);
		PrintOneCurrencyRecord(Currency);
		char Answer = 'n';
		cout << "Are You Sure To Update This Currency y/n ? ";
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y')
		{
			float NewRate =0;
			cout << "Please Enter a New Rate: ";
			NewRate = clsInputValidate::ReadFloatNumber();
			Currency.UpdateRate(NewRate);
			cout << "Currency Rate Updated Successfully :)\n";
			PrintOneCurrencyRecord(Currency);
		}
	}


};

