#pragma once
using namespace std;
#include <iostream>
#include "clsUser.h"
#include "clsMainMenuScreen.h"
#include "Global.h"
class clsLoginScreen
{
private:

public:

	static bool Login() {
		bool LoginFailed = false;
		int Counter = 3;
		system("cls");
		do
		{
			if (LoginFailed)
			{
				cout << "Invalid Username/Password, Please Enter a Valid One...\n\n";
				cout << "You have " << Counter << " Trials\n";
			}
			string Username,Password;
			cout << "Username: ";
			cin >> Username;
			cout << "Password: ";
			cin >> Password;
			CurrentUser = clsUser::Find(Username, Password);
			LoginFailed = CurrentUser.IsEmpty();
			Counter--;
		} while (LoginFailed && Counter > 0);
		if (Counter ==0)
		{
			cout << "You have 0 Trials, System Was Locked...\n";
			return false;
		}
		CurrentUser.SaveLogInfo();
		clsMainMenuScreen::ShowMainMenu();
		return true;
	}

};

