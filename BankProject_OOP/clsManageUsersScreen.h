#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsListUsersScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"
using namespace std;

class clsManageUsersScreen : public clsScreen
{

private:
	static enum enManageUsersChoices { List = 1, Add = 2, Delete = 3, Update = 4, Find = 5, MainMenu = 6 };
	static void _UsersList(){
		system("cls");
		clsListUsersScreen::PrintUsersList();
		system("pause");
	}
	static void _AddUsers() {
		system("cls");
		clsAddNewUserScreen::AddNewUser();
		system("pause");
	}
	static void _DeleteUsers() {
		system("cls");
		clsDeleteUserScreen::DeleteUser();
		system("pause");
	}
	static void _UpdateUsers() {
		system("cls");
		clsUpdateUserScreen::UpdateUser();
		system("pause");
	}
	static void _FindUsers() {
		system("cls");
		clsFindUserScreen::FindUser();
		system("pause");
	}

	static int _ReadManageUsersChoice() {
		cout << "Please Enter A Num From 1 To 6: ";
		return clsInputValidate::ReadIntNumberBetween(1, 6);
	}
	static void _PerformManageUsers(enManageUsersChoices Choice) {
		switch (Choice)
		{
		case clsManageUsersScreen::List:
			_UsersList();
			ShowManageUsersScreen();
			break;
		case clsManageUsersScreen::Add:
			_AddUsers();
			ShowManageUsersScreen();
			break;
		case clsManageUsersScreen::Delete:
			_DeleteUsers();
			ShowManageUsersScreen();
			break;
		case clsManageUsersScreen::Update:
			_UpdateUsers();
			ShowManageUsersScreen();
			break;
		case clsManageUsersScreen::Find:
			_FindUsers();
			ShowManageUsersScreen();
			break;
		case clsManageUsersScreen::MainMenu:
			break;
		default:
			break;
		}
	}

public:
	static void ShowManageUsersScreen() {
		system("cls");
		clsScreen::ShowScreenHeader("\t\tManage Users Menu");
		cout << "[1] Users List\n";
		cout << "[2] Add Users\n";
		cout << "[3] Delete Users\n";
		cout << "[4] Update Users\n";
		cout << "[5] Find Users\n";
		cout << "[6] Main Menu\n";
		cout << "====================================\n";
		_PerformManageUsers(enManageUsersChoices(_ReadManageUsersChoice()));
	}
};

