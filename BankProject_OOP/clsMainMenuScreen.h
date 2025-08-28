#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsShowClientsScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsMenuScreen.h"
#include "clsManageUsersScreen.h"
#include "Global.h"
#include "clsLoginRegisterScreen.h"
#include "clsCurrencyMainMenu.h"
using namespace std;

class clsMainMenuScreen : protected clsScreen
{
private:

	enum enMainMenuChoices { Show = 1, Add = 2, Delete = 3, Update = 4, Find = 5, Transactions = 6, ManageUsers = 7,LoginRegister = 8,CurrencyExchange = 9,Logout = 10 };
	static void _ShowClientsListScreen() {
		if (!CheckAccessRights(clsUser::enPermessions::pListClient))
		{
			return;
		}
		clsShowClientsScreen::PrintClientsData();
		system("pause");
	}
	static void _AddClientsScreen() {
		if (!CheckAccessRights(clsUser::enPermessions::pAddNewClient))
		{
			return;
		}
		clsAddNewClientScreen::AddNewClient();
		system("pause");
	}
	static void _DeleteClientsScreen() {
		if (!CheckAccessRights(clsUser::enPermessions::pDeleteClient))
		{
			return;
		}
		clsDeleteClientScreen::DeleteClient();
		system("pause");
	}
	static void _UpdateClientsScreen() {
		if (!CheckAccessRights(clsUser::enPermessions::pUpdateClient))
		{
			return;
		}
		clsUpdateClientScreen::UpdateClients();
		system("pause");
	}
	static void _FindClientsScreen() {
		if (!CheckAccessRights(clsUser::enPermessions::pFindClient))
		{
			return;
		}
		clsFindClientScreen::ShowFindClientScreen();
		system("pause");
	}
	static void _TransactionsScreen() {
		if (!CheckAccessRights(clsUser::enPermessions::pTransactions))
		{
			return;
		}
		clsTransactionsMenuScreen::ShowTransactionsMenuScreen();
	}
	static void _ManageUsersScreen() {
		if (!CheckAccessRights(clsUser::enPermessions::pManageUsers))
		{
			return;
		}
		clsManageUsersScreen::ShowManageUsersScreen();
	}
	static void _LoginRegister() {
		if (!CheckAccessRights(clsUser::enPermessions::pLoginInfo))
		{
			return;
		}
		clsLoginRegisterScreen::PrintLoginInfo();
	}
	static void _CurrencyExchange() {
		if (!CheckAccessRights(clsUser::enPermessions::pCurrencyExchange))
		{
			return;
		}
		clsCurrencyMainMenu::ShowMainMenu();
	}
	static void _Logout() {
		CurrentUser = clsUser::Find("", "");
	}

	static short _ReadMainMenuChoice() {
		short Choice;
		cout << "Please Enter A Num From [1] To [10]: ";
		Choice = clsInputValidate::ReadIntNumberBetween(1, 10);
		return Choice;
	}

	static void _PerformMainMenu(enMainMenuChoices Choice) {
		switch (Choice)
		{
		case clsMainMenuScreen::Show:
			system("cls");
			_ShowClientsListScreen();
			ShowMainMenu();
			break;
		case clsMainMenuScreen::Add:
			system("cls");
			_AddClientsScreen();
			ShowMainMenu();
			break;
		case clsMainMenuScreen::Delete:
			system("cls");
			_DeleteClientsScreen();
			ShowMainMenu();
			break;
		case clsMainMenuScreen::Update:
			system("cls");
			_UpdateClientsScreen();
			ShowMainMenu();
			break;
		case clsMainMenuScreen::Find:
			system("cls");
			_FindClientsScreen();
			ShowMainMenu();
			break;
		case clsMainMenuScreen::Transactions:
			system("cls");
			_TransactionsScreen();
			ShowMainMenu();
			break;
		case clsMainMenuScreen::ManageUsers:
			system("cls");
			_ManageUsersScreen();
			ShowMainMenu();
			break;
		case clsMainMenuScreen::LoginRegister:
			system("cls");
			_LoginRegister();
			ShowMainMenu();
			break;
		case clsMainMenuScreen::CurrencyExchange:
			system("cls");
			_CurrencyExchange();
			ShowMainMenu();
			break;
		case clsMainMenuScreen::Logout:
			break;
		default:
			break;
		}
	}

public:

	static void ShowMainMenu() {
		system("cls");
		clsScreen::ShowScreenHeader("\t\tMainMenu");
		cout << "[1] Show Clients List\n";
		cout << "[2] Add Clients\n";
		cout << "[3] Delete Clients\n";
		cout << "[4] Update Clients\n";
		cout << "[5] Find Clients\n";
		cout << "[6] Tansactions Menu\n";
		cout << "[7] Manage Users\n";
		cout << "[8] Login Info\n";
		cout << "[9] Currency Exchange\n";
		cout << "[10] Logout\n";
		cout << "====================================\n";
		_PerformMainMenu(enMainMenuChoices(_ReadMainMenuChoice()));





	}


};

