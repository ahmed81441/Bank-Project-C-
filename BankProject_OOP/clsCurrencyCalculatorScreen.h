#pragma once
#include <iostream>
using namespace std;
#include "clsScreen.h"
#include <iomanip>
#include "clsCurrency.h"
#include "clsInputValidate.h"
class clsCurrencyCalculatorScreen : clsScreen
{
private:
	static clsCurrency _GetCurrency(string Message) {
		cout << Message;
		string Code = clsInputValidate::ReadString();

		while (!clsCurrency::IsExist(Code))
		{
			cout << "This Currency Is NOT Found :(\n\n";
			cout << Message;
			Code = clsInputValidate::ReadString();
		}
		clsCurrency Currency= clsCurrency::FindByCurrencyCode(Code);
		return Currency;
	}

	static void _PrintOneCurrencyRecord(clsCurrency Currency) {
		cout << "\n\nCurrency Card: \n";
		cout << "------------------------------------\n";
		cout << "Country: " << Currency.Country() << endl;
		cout << "Code:" << Currency.CurrencyCode() << endl;
		cout << "Name: " << Currency.CurrencyName() << endl;
		cout << "Rate: " << Currency.Rate() << endl;
		cout << "------------------------------------\n";
	}
	static void _PrintCalculationResults(clsCurrency Currency1,clsCurrency Currency2,float Amount) {
		cout << "Converting From:\n\n";
		_PrintOneCurrencyRecord(Currency1);
		cout << Amount << " " << Currency1.CurrencyCode() << " = " <<  Currency1.ConvertToUSD(Amount) << " USD\n";
		if (Currency2.CurrencyCode() == "USD")
		{
			return;
		}
		cout << "Converting From USD To:\n\n";
		_PrintOneCurrencyRecord(Currency2);
		cout << Amount << " " << Currency1.CurrencyCode() << " = " <<
			Currency1.ConvertToOtherCurrencies(Amount,Currency2) << " " << Currency2.CurrencyCode() <<  " \n";

	}


public:

	static void ShowCurrencyCalculatorScreen() {
		char Answer = 'y';
		while (Answer == 'y' || Answer == 'Y') {
			system("cls");

			clsCurrency Currency1 = _GetCurrency("Please Enter Currency1 Code: ");
			clsCurrency Currency2 = _GetCurrency("Please Enter Currency2 Code: ");
			cout << "\nPlease Enter Amount To Exchange: ";
			float Amount = clsInputValidate::ReadFloatNumber();
			_PrintCalculationResults(Currency1, Currency2, Amount);
			cout << "Do You Want Another Calculation y/n ? ";
			cin >> Answer;
		}

	}

};

