#pragma once
using namespace std;
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsMainMenuScreen.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogScreen.h"
class clsTransactionsMenuScreen : public clsScreen 
{
private:

	static enum enTransactionMenuChoices { Deposit = 1, Withdraw = 2, TotalBalances = 3,Transfer = 4,TransferLog =5 ,MainMenu = 6 };
	static int _ReadTransactionsMenuChoice() {
		return clsInputValidate::ReadIntNumberBetween(1, 6);
	}
	static void _DepositScreen() {
		clsDepositScreen::DepositScreen();
		system("pause");
	}
	static void _WithdrawScreen() {
		clsWithdrawScreen::WithdrawScreen();
		system("pause");
	}
	static void _TotalBalancesScreen() {
		clsTotalBalancesScreen::ShowTotalBalances();
		system("pause");
	}
	static void _TransferScreen() {
		clsTransferScreen::TransferScreen();
		system("pause");
	}
	static void _TransferLogScreen() {
		clsTransferLogScreen::PrintClientsData();
		system("pause");
	}
	static void _PerformTransactionsMenu(enTransactionMenuChoices Choice) {
		switch (Choice)
		{
		case clsTransactionsMenuScreen::Deposit:
			system("cls");
			_DepositScreen();
			ShowTransactionsMenuScreen();
			break;
		case clsTransactionsMenuScreen::Withdraw:
			system("cls");
			_WithdrawScreen();
			ShowTransactionsMenuScreen();
			break;
		case clsTransactionsMenuScreen::TotalBalances:
			system("cls");
			_TotalBalancesScreen();
			ShowTransactionsMenuScreen();
			break;
		case clsTransactionsMenuScreen::Transfer:
			system("cls");
			_TransferScreen();
			ShowTransactionsMenuScreen();
			break;
		case clsTransactionsMenuScreen::TransferLog:
			system("cls");
			_TransferLogScreen();
			ShowTransactionsMenuScreen();
			break;
		case clsTransactionsMenuScreen::MainMenu:
			system("cls");
			break;
		default:
			break;
		}
	}


public:
	static void ShowTransactionsMenuScreen() {
		system("cls");
		clsScreen::ShowScreenHeader("\t\tTransactions Menu");
		cout << "[1] Deposit\n";
		cout << "[2] Withdraw\n";
		cout << "[3] Total Balances\n";
		cout << "[4] Transfer\n";
		cout << "[5] Transfer Log\n";
		cout << "[6] Main Menu\n";

		cout << "====================================\n";
		_PerformTransactionsMenu(enTransactionMenuChoices(_ReadTransactionsMenuChoice()));
	}
};

