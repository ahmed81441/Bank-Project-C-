#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
using namespace std;
class clsFindClientScreen :protected clsScreen
{

private:
    static void _Print(clsBankClient Client) {

        cout << "-------------------------------\n";
        cout << "\tClient Data\n";
        cout << "-------------------------------\n";
        cout << "Name: " << Client.GetFullName() << "\n";
        cout << "Phone Number: " << Client.GetPhoneNumber() << "\n";
        cout << "Email: " << Client.GetEmail() << "\n";
        cout << "Account Number: " << Client.GetAccountNumber() << "\n";
        cout << "PIN Code: " << Client.PINCode << "\n";
        cout << "Balance: " << Client.Balance << "\n";
        cout << "-------------------------------\n";

    }

public:

    static void ShowFindClientScreen()
    {

        ShowScreenHeader("\tFind Client Screen");

        string AccountNumber;
        cout << "\nPlease Enter Account Number: ";
        AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);

        if (!Client1.IsEmpty())
        {
            cout << "\nClient Found :-)\n";
        }
        else
        {
            cout << "\nClient Was not Found :-(\n";
        }

        _Print(Client1);

    }

};

