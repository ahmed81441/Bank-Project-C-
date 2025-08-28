#pragma once
#include <iostream>
#include <iomanip>
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
#include "clsMainMenuScreen.h"
#include "clsScreen.h"
#include "clsUser.h"
using namespace std;
class clsListUsersScreen : clsScreen
{
private:
	static void PrintOneUserData(clsUser User) {
		cout << setw(8) << left << "" << "| " << setw(12) << left << User.Username;
		cout << "| " << left << setw(25) << User.GetFullName();
		cout << "| " << left << setw(12) << User.PhoneNumber;
		cout << "| " << left << setw(20) << User.Email;
		cout << "| " << left << setw(10) << User.Password;
		cout << "| " << left << setw(12) << User.Permessions;
	}
public:
	static void PrintUsersList() {
		clsScreen::ShowScreenHeader("\t\tUsers List  Screen");
		vector <clsUser> vUsers = clsUser::UsersData();
		cout << "\n\t\t\t\t\tUsers List (" << vUsers.size() << ") User(s).";

		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "______________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(12) << "UserName";
		cout << "| " << left << setw(25) << "Full Name";
		cout << "| " << left << setw(12) << "Phone";
		cout << "| " << left << setw(20) << "Email";
		cout << "| " << left << setw(10) << "Password";
		cout << "| " << left << setw(12) << "Permissions";
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "______________________________________________\n" << endl;


		if (vUsers.size() == 0)
			cout << "\t\t\t\tNo Clients Available In the System!";
		else
		{
			for (clsUser& i : vUsers)
			{
				PrintOneUserData(i);
				cout << "\n";
			}
		}
	}



};

