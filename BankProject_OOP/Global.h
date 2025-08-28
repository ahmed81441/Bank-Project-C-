#pragma once

#include <iostream>
using namespace std;

#include "clsUser.h"

clsUser CurrentUser = clsUser::Find("", "");

static bool CheckAccessRights(clsUser::enPermessions Permession) {
	if (!CurrentUser.CheckPermession(Permession))
	{
		cout << "==================================================\n";
		cout << "\t\t Access Denied! Contact Your Admin...\n";
		cout << "==================================================\n";
		system("pause");
		return false;
	}
	else
	{
		return true;
	}

}