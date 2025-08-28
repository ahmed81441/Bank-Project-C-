#pragma once
using namespace std;
#include <iostream>
#include "clsScreen.h"
#include <iomanip>
#include "clsUser.h"
class clsLoginRegisterScreen : clsScreen
{
private:
	static void _PrintOneLine(clsUser::stLoginInfo User) {
		cout << "|" << setw(25) << User.DateTime;
		cout << "|" << setw(20) << User.Username;
		cout << "|" << setw(20) << User.Password;
		cout << "|" << setw(10) << User.Permessions << "\n";
		
	}
public:
	static void PrintLoginInfo() {
		vector <clsUser::stLoginInfo> AllInfo = clsUser::LoadLoginInfoFile();
		cout << "--------------------------------------------------------------------------------------------\n";
		cout << "\t\t\t\t\t\t(" << AllInfo.size() << ") Info\n";
		cout << "--------------------------------------------------------------------------------------------\n";
		cout << "|" << setw(25) << "Date Time";
		cout << "|" << setw(20) << "Username";
		cout << "|" << setw(20) << "Password";
		cout << "|" << setw(10) << "Permessions" << "\n";
		for (clsUser::stLoginInfo &i : AllInfo )
		{
			_PrintOneLine(i);
		}
		cout << "--------------------------------------------------------------------------------------------\n";
		system("pause");
	}
};

