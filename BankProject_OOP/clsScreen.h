#pragma once
#include "Global.h"
#include <iostream>
#include "clsDate.h"
using namespace std;
class clsScreen
{
private:




public:

	static void ShowScreenHeader(string Header) {
		cout << "=================================================================\n";
		cout << Header << "\n";
		cout << "=================================================================\n";
		cout << "\t\tUsername: " << CurrentUser.Username << "\n";

		cout << "\t\tDate: ";
		clsDate Date;
		Date.Print();
		cout << endl;
	}

};

