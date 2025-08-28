#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "clsString.h"
#include "clsPerson.h"
#include <fstream>
#include "Global.h"
using namespace std;
string _ClientsFile = "Clients.txt";
string _Separator = "#//#";
class clsBankClient : public clsPerson
{
private:
	enum enMode { EmptyMode = 0, UpdateMode = 1,AddNewMode=2 };
	string _AccountNumber;
	string _PINCode;
	double _Balance;
	enMode _Mode;
	bool _MarkedForDeleted = false;
	static clsBankClient _ConvertLineToClient(string Line, string Separator = "#//#") {
		vector <string> vWords = clsString::Split(Line, Separator);

		return clsBankClient(enMode::UpdateMode, vWords[0], vWords[1], vWords[2],
			vWords[3], vWords[4], vWords[5], stod(vWords[6]));
	}


	static clsBankClient _GetEmptyClient() {
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}
	
	static string _ConvertClientToLine(clsBankClient Client) {
		string Line = "";
		Line += Client.FristName + _Separator;
		Line += Client.LastName + _Separator;
		Line += Client.Email + _Separator;
		Line += Client.PhoneNumber + _Separator;
		Line += Client.GetAccountNumber() + _Separator;
		Line += Client.PINCode + _Separator;
		Line += to_string(Client.Balance);
		return Line;

	}

	static vector <clsBankClient> _LoadClientsDataFromFile() {
		vector <clsBankClient> ClientsData;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);
		while (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line)) {
				clsBankClient Client = _ConvertLineToClient(Line);
				ClientsData.push_back(Client);
			}

			MyFile.close();
		}
		return ClientsData;
	}

	static void _SaveClientsDataToFile(vector <clsBankClient> ClientsData) {
		string Line;
		fstream MyFile;
		MyFile.open(_ClientsFile, ios::out);
		while (MyFile.is_open()) {
			for (clsBankClient &i : ClientsData)
			{
				if (i._MarkedForDeleted == false)
				{
					Line = _ConvertClientToLine(i);
					MyFile << Line << endl;
				}
			}
			MyFile.close();
		}
	}

	 void _Update() {
		vector <clsBankClient> BankClients = _LoadClientsDataFromFile();
		
		for (clsBankClient &i : BankClients)
		{
			if (i.GetAccountNumber() == GetAccountNumber()) {
				i = *this;
				break;
			}
		}
		_SaveClientsDataToFile(BankClients);
	}

	 void _AddNew() {
		 _AddDataLineToFile(_ConvertClientToLine(*this));
	 }

	 void _AddDataLineToFile(string stDataLine) {
		 fstream MyFile;
		 MyFile.open("Clients.txt", ios::out | ios::app);

		 if (MyFile.is_open())
		 {

			 MyFile << stDataLine << endl;

			 MyFile.close();
		 }

	 }



public:

	struct stTransferLogRecord {
		string DateTime, SourceAccountNumber, DestenationAccountNumber;
		float Amount, srcBalanceAfter, desBalanceAfter;
		string Username;
	};

	string _PrepareTransferLogRecord(float Amount, clsBankClient DestenationClient) {
		string Line = "";
		Line += clsDate::GetSystemDateTimeString() + _Separator;
		Line += GetAccountNumber() + _Separator;
		Line += DestenationClient.GetAccountNumber() + _Separator;
		Line += to_string(Amount) + _Separator;
		Line += to_string(Balance) + _Separator;
		Line += to_string(DestenationClient.Balance) + _Separator;
		Line += CurrentUser.Username;

		return Line;
	}
	static stTransferLogRecord _ConvertLineToTransferLogRecord(string Line) {
		stTransferLogRecord Record;
		vector <string> Data = clsString::Split(Line, "#//#");
		Record.DateTime = Data[0];
		Record.SourceAccountNumber = Data[1];
		Record.DestenationAccountNumber = Data[2];
		Record.Amount = stof(Data[3]);
		Record.srcBalanceAfter = stof(Data[4]);
		Record.desBalanceAfter = stof(Data[5]);
		Record.Username = Data[6];
		return Record;
	}

	void _RegisterTransferLog(float Amount, clsBankClient DestenationClient) {
		string Line = _PrepareTransferLogRecord(Amount, DestenationClient);
		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::out | ios::app);
		if (MyFile.is_open())
		{
			MyFile << Line << "\n";
			MyFile.close();
		}
	}

	string GetAccountNumber() {
		return _AccountNumber;
	}
	string GetPINCode() {
		return _PINCode;
	}
	void SetPINCode(string PINCode) {
		_PINCode = PINCode;
	}
	__declspec(property(get = GetPINCode, put = SetPINCode)) string PINCode;
	double GetBalance() {
		return _Balance;
	}
	void SetBalance(double Balance) {
		_Balance = Balance;
	}
	__declspec(property(get = GetBalance, put = SetBalance)) double Balance;

	clsBankClient(enMode Mode, string FristName, string LastName,  string Email, string PhoneNumber, string AccountNumber, string PINCode, double Balance)
		: clsPerson(FristName, LastName, PhoneNumber, Email)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PINCode = PINCode;
		_Balance = Balance;
	}

	bool IsEmpty() {
		return _Mode == EmptyMode;
	}
	static clsBankClient Find( string AccountNumber, string PINCode) {
		fstream File;
		vector <clsBankClient> vClients;

		File.open("Clients.txt", ios::in);
		if (File.is_open())
		{
			string Line;
			while (getline(File, Line))
			{
				clsBankClient Client = _ConvertLineToClient(Line);
				if (Client.GetAccountNumber() == AccountNumber && Client.PINCode == PINCode)
				{
					File.close();
					return Client;
				}
				vClients.push_back(Client);
			}
			return _GetEmptyClient();
		}

	}
	static clsBankClient Find( string AccountNumber) {
		fstream File;
		vector <clsBankClient> vClients;
		File.open("Clients.txt", ios::in);
		if (File.is_open())
		{
			string Line;
			while (getline(File, Line))
			{
				clsBankClient Client = _ConvertLineToClient(Line);
				if (Client.GetAccountNumber() == AccountNumber)
				{
					File.close();
					return Client;
				}
				vClients.push_back(Client);
			}
			return _GetEmptyClient();
		}

	}
	enum enSaveResults { svSuccessed = 0, svFailedEmptyObject = 1 , svFailedClientExist =2};

	enSaveResults Save() {
		switch (_Mode)
		{
		case clsBankClient::EmptyMode:
			return svFailedEmptyObject;
			break;
		case clsBankClient::UpdateMode:
			_Update();
			return svSuccessed;
			break;
		case clsBankClient::AddNewMode:
			if (IsClientExist(GetAccountNumber()))
			{
				return svFailedClientExist;
			}
			_AddNew();
			return svSuccessed;
			break;
		default:
			break;
		}
	}

	static clsBankClient NewClient(string AccountNumber) {
		return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
	}

	bool Delete() {
		vector <clsBankClient> Clients = _LoadClientsDataFromFile();
		for (clsBankClient &i :Clients)
		{
			if (_AccountNumber == i.GetAccountNumber()) {
				i._MarkedForDeleted = true;
				break;
			}
			
		}
		_SaveClientsDataToFile(Clients);
		*this = _GetEmptyClient();
		return true;
	}

	static vector <clsBankClient> ClientsData() {
		return _LoadClientsDataFromFile();
	}

	static float GetTotalBalances() {
		vector <clsBankClient> Clients = clsBankClient::_LoadClientsDataFromFile();
		double  TotalBalances = 0;
		for (clsBankClient& i : Clients)
		{
			TotalBalances += i.Balance;

		}
		return TotalBalances;

	}

	/*void Print() {

		cout << "-------------------------------\n";
		cout << "\tClient Data\n";
		cout << "-------------------------------\n";
		cout << "Name: " << GetFullName() << "\n";
		cout << "Phone Number: " << GetPhoneNumber() << "\n";
		cout << "Email: " << GetEmail() << "\n";
		cout << "Account Number: " << _AccountNumber << "\n";
		cout << "PIN Code: " << _PINCode << "\n";
		cout << "Balance: " << _Balance << "\n";
		cout << "-------------------------------\n";

	}*/

	static bool IsClientExist(string AccountNumber) {
		clsBankClient Client = Find(AccountNumber);
		return !Client.IsEmpty();
	}
	void Deposit(double Amount) {
		Balance += Amount;
		_Update();
	}
	bool Withdraw(double Amount) {
		if (Amount > Balance)
		{
			return false;
		}
		else
		{
			Balance -= Amount;
			_Update();
			return true;
		}
	}
	bool Transfer(float Amount, clsBankClient &DestenationClient) {
		if (Amount > Balance) {
			return false;
		}
		Withdraw(Amount);
		DestenationClient.Deposit(Amount);
		_RegisterTransferLog(Amount, DestenationClient);
		return true;
	}
	static vector <stTransferLogRecord>LoadTransferLogFile() {
		fstream MyFile;
		vector <stTransferLogRecord> Data;
		stTransferLogRecord Record;
		string Line;
		MyFile.open("TransferLog.txt", ios::in);
		if (MyFile.is_open())
		{
			while (getline(MyFile, Line)) {
				Record = _ConvertLineToTransferLogRecord(Line);
				Data.push_back(Record);
			}
			MyFile.close();
		}
		return Data;
	}
};