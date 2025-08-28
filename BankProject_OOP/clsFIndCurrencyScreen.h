#pragma once
#include <iostream>
using namespace std;
#include "clsScreen.h"
#include <iomanip>
#include "clsCurrency.h"
#include "clsInputValidate.h"
class clsFIndCurrencyScreen :clsScreen
{
private:

	enum enChoice { enCountry = 1, enCode = 2 };
	static int ChooseAChoice() {
		return clsInputValidate::ReadIntNumberBetween(1, 2);
	}

	static void PrintOneCurrencyRecord(clsCurrency Currency) {
		cout << "\n\nCurrency Card: \n";
		cout << "------------------------------------\n";
		cout << "Country: " << Currency.Country() << endl;
		cout << "Code:" << Currency.CurrencyCode() << endl;
		cout << "Name: " << Currency.CurrencyName() << endl;
		cout << "Rate: " << Currency.Rate() << endl;
		cout << "------------------------------------\n";
	}

	static void FindByCountry() {
		string Country;
		cout << "Please Enter a Country Name: ";
		Country = clsInputValidate::ReadString();
		
		clsCurrency Currency = clsCurrency::FindByConutry(Country);
		while (Currency.IsEmpty())
		{
			cout << "This Currency Is NOT Found :(\n\n";
			cout << "Please Enter a Country Name: ";
			Country = clsInputValidate::ReadString();
			clsCurrency Currency = clsCurrency::FindByConutry(Country);
		}
		PrintOneCurrencyRecord(Currency);
		
	}
	
	static void FindByCode() {
		string Code;
		cout << "Please Enter a Currency Code: ";
		Code = clsInputValidate::ReadString();

		while (!clsCurrency::IsExist(Code))
		{
			cout << "This Currency Is NOT Found :(\n\n";
			cout << "Please Enter a Country Name: ";
			Code = clsInputValidate::ReadString();
		}
		clsCurrency Currency = clsCurrency::FindByCurrencyCode(Code);
		PrintOneCurrencyRecord(Currency);
	}
	static void _PerformFindCurrency(enChoice Choice) {
		switch (Choice)
		{
		case clsFIndCurrencyScreen::enCountry:
			FindByCountry();
			break;
		case clsFIndCurrencyScreen::enCode:
			FindByCode();
			break;
		default:
			break;
		}
	}

public:
	
	static void ShowFindCurrencyScreen() {
		ShowScreenHeader("\tFind Currency Screen.");
		cout << "Choose Find By [1] Country or [2] Code: ";
		_PerformFindCurrency(enChoice(ChooseAChoice()));
	}


};

