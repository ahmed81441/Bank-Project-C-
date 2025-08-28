#pragma once
#include <iostream>
#include "clsMainMenuScreen.h"
#include "clsScreen.h"
#include "clsCurrenciesListScreen.h"
#include "clsFIndCurrencyScreen.h"
#include "clsUpdateCurrencyRate.h"
#include "clsCurrencyCalculatorScreen.h"
using namespace std;

class clsCurrencyMainMenu : clsScreen
{
private:

	static enum enMainMenu { CurrenciesList = 1, FindCurrency = 2, UpdateRate = 3, CurrencyCalculator = 4,MainMenu =5 };
	static void _CurrenciesList() {
		system("cls");

		clsCurrenciesListScreen::ShowCurrenciesList();
		system("pause");
	}
	static void _FindCurrency() {
		system("cls");
		clsFIndCurrencyScreen::ShowFindCurrencyScreen();
		system("pause");

	}
	static void _UpdateRate() {
		system("cls");
		clsUpdateCurrencyRate::UpdateCurrencyRateScreen();
		system("pause");

	}
	static void _CurrencyCalculator() {
		system("cls");

		clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
		system("pause");

	}
	static short _ReadMainMenuChoice() {
		short Choice;
		cout << "Please Enter A Num From [1] To [5]: ";
		Choice = clsInputValidate::ReadIntNumberBetween(1, 9);
		return Choice;
	}
public:

	static void _PerformCurrenciesMainMenu(enMainMenu Choice) {
		ShowScreenHeader("\t\tCurrency Screen.");
		switch (Choice)
		{
		case clsCurrencyMainMenu::CurrenciesList:
			_CurrenciesList();
			system("cls");
			ShowMainMenu();
			break;
		case clsCurrencyMainMenu::FindCurrency:
			_FindCurrency();
			system("cls");
			ShowMainMenu();
			break;
		case clsCurrencyMainMenu::UpdateRate:
			_UpdateRate();
			system("cls");
			ShowMainMenu();
			break;
		case clsCurrencyMainMenu::CurrencyCalculator:
			_CurrencyCalculator();
			system("cls");
			ShowMainMenu();
			break;
		case clsCurrencyMainMenu::MainMenu:
			break;
		default:
			break;
		}
	}
	static void ShowMainMenu() {
		system("cls");
		clsScreen::ShowScreenHeader("\t\tMainMenu");
		cout << "[1] Currencies List.\n";
		cout << "[2] Find Currencies.\n";
		cout << "[3] Update Rate.\n";
		cout << "[4] Currency Calculator.\n";
		cout << "[5] Main Menu.\n";
		cout << "====================================\n";
		_PerformCurrenciesMainMenu(enMainMenu(_ReadMainMenuChoice()));

	}

};

