#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "clsString.h"
#include "clsPerson.h"
#include <fstream>
#include "clsDate.h"
#include"clsUtil.h"
using namespace std;
string _UsersFile = "Users.txt";
class clsUser : public clsPerson {

private:
	

	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
	string _Username;
	string _Password;
	int _Permessions;

	enMode _Mode;
	bool _MarkedForDeleted = false;
	static clsUser _ConvertLineToUser(string Line, string Separator = "#//#") {
		vector <string> vWords = clsString::Split(Line, Separator);

		return clsUser(enMode::UpdateMode, vWords[0], vWords[1], vWords[2],
			vWords[3], vWords[4],clsUtil::DecryptText(vWords[5]), stod(vWords[6]));
	}


	static clsUser _GetEmptyUser() {
		return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

	static string _ConvertUserToLine(clsUser User) {
		string _Separator = "#//#";
		string Line = "";
		Line += User.FristName + _Separator;
		Line += User.LastName + _Separator;
		Line += User.Email + _Separator;
		Line += User.PhoneNumber + _Separator;
		Line += User.Username + _Separator;
		Line += clsUtil::EncryptText(User.Password) + _Separator;
		Line += to_string(User.Permessions);
		return Line;

	}

	static vector <clsUser> _LoadUsersDataFromFile() {
		vector <clsUser> UsersData;
		fstream MyFile;
		MyFile.open("Users.txt", ios::in);
		while (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line)) {
				clsUser User = _ConvertLineToUser(Line);
				UsersData.push_back(User);
			}

			MyFile.close();
		}
		return UsersData;
	}

	static void _SaveUsersDataToFile(vector <clsUser> UsersData) {
		string Line;
		fstream MyFile;
		MyFile.open(_UsersFile, ios::out);
		while (MyFile.is_open()) {
			for (clsUser& i : UsersData)
			{
				if (i._MarkedForDeleted == false)
				{
					Line = _ConvertUserToLine(i);
					MyFile << Line << endl;
				}
			}
			MyFile.close();
		}
	}

	void _Update() {
		vector <clsUser> BankUsers = _LoadUsersDataFromFile();

		for (clsUser& i : BankUsers)
		{
			if (i.Username == Username) {
				i = *this;
				break;
			}
		}
		_SaveUsersDataToFile(BankUsers);
	}

	void _AddNew() {
		_AddDataLineToFile(_ConvertUserToLine(*this));
	}

	void _AddDataLineToFile(string stDataLine) {
		fstream MyFile;
		MyFile.open("Users.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}
	string ConvertLoginInfoToLine(string Separetor = "#//#") {
		string Line = "";
		Line += clsDate::GetSystemDateTimeString() + Separetor;
		Line += Username + Separetor;
		Line += clsUtil::DecryptText(Password) + Separetor;
		Line += to_string(Permessions);
		return Line;
	}
	


public:
	static struct stLoginInfo
	{
		string DateTime, Username, Password;
		int Permessions;

	};
	static stLoginInfo ConvertLineToLoginInfo(string Line) {
		vector <string> Data = clsString::Split(Line, "#//#");
		stLoginInfo User;
		User.DateTime = Data[0];
		User.Username = Data[1];
		User.Password = clsUtil::DecryptText(Data[2]);
		User.Permessions = stoi(Data[3]);
		return User;
	}
	static enum enPermessions {
		pAll = -1, pListClient = 1, pAddNewClient = 2, pDeleteClient = 4,
		pUpdateClient = 8, pFindClient = 16, pTransactions = 32, pManageUsers = 64
		,pLoginInfo = 128 ,pCurrencyExchange =256
	};

	void SetUsername(string Username) {
		_Username = Username;
	}
	string GetUsername() {
		return _Username;
	}
	__declspec(property(get = GetUsername, put = SetUsername)) string Username;

	void SetPassword(string Password) {
		_Password = Password;
	}
	string GetPassword() {
		return _Password;
	}
	__declspec(property(get = GetPassword, put = SetPassword)) string Password;


	void SetPermessions(int Permessions) {
		_Permessions = Permessions;
	}
	int GetPermessions() {
		return _Permessions;
	}
	__declspec(property(get = GetPermessions, put = SetPermessions)) int Permessions;



	clsUser(enMode Mode, string FristName, string LastName, string Email, string PhoneNumber, string Username, string Password, int Permessions)
		: clsPerson(FristName, LastName, PhoneNumber, Email)
	{
		_Mode = Mode;
		_Username = Username;
		_Password = Password;
		_Permessions = Permessions;
	}

	bool IsEmpty() {
		return _Mode == EmptyMode;
	}
	static clsUser Find(string Username, string Password) {
		fstream File;
		vector <clsUser> vClients;

		File.open("Users.txt", ios::in);
		if (File.is_open())
		{
			string Line;
			while (getline(File, Line))
			{
				clsUser User = _ConvertLineToUser(Line);
				if (User.Username == Username && User.Password == Password)
				{
					File.close();
					return User;
				}
				vClients.push_back(User);
			}
			return _GetEmptyUser();
		}

	}
	static clsUser Find(string Username) {
		fstream File;
		vector <clsUser> vUsers;
		File.open("Users.txt", ios::in);
		if (File.is_open())
		{
			string Line;
			while (getline(File, Line))
			{
				clsUser User = _ConvertLineToUser(Line);
				if (User.Username == Username)
				{
					File.close();
					return User;
				}
				vUsers.push_back(User);
			}
			return _GetEmptyUser();
		}

	}
	enum enSaveResults { svSuccessed = 0, svFailedEmptyObject = 1, svFailedClientExist = 2 };

	enSaveResults Save() {
		switch (_Mode)
		{
		case clsUser::EmptyMode:
			return svFailedEmptyObject;
			break;
		case clsUser::UpdateMode:
			_Update();
			return svSuccessed;
			break;
		case clsUser::AddNewMode:
			if (IsUserExist(Username))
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

	static clsUser NewUser(string Username) {
		return clsUser(enMode::AddNewMode, "", "", "", "", Username, "", 0);
	}

	bool Delete() {
		vector <clsUser> Users = _LoadUsersDataFromFile();
		for (clsUser& i : Users)
		{
			if (Username == i.Username) {
				i._MarkedForDeleted = true;
				break;
			}

		}
		_SaveUsersDataToFile(Users);
		*this = _GetEmptyUser();
		return true;
	}

	static vector <clsUser> UsersData() {
		return _LoadUsersDataFromFile();
	}

	static clsUser GetNewUserObject(string UserName)
	{
		return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
	}

	static bool IsUserExist(string Username) {
		clsUser User = Find(Username);
		return !User.IsEmpty();
	}
	 bool CheckPermession(enPermessions Permession){
	
		if (enPermessions::pAll == this->Permessions)
		{
			return true;
		}
		else if ((this->Permessions & Permession) == Permession)
		{
			return true;
		}
		else
		{
			return false;
		}
	
	}
	 void SaveLogInfo() {
		 string Line = ConvertLoginInfoToLine();
		 fstream MyFile;
		 MyFile.open("LogFile.txt", ios::out | ios::app);
		 if (MyFile.is_open()) {
			 MyFile << Line << "\n";
			 MyFile.close();
		 }
	}
	 static vector <stLoginInfo> LoadLoginInfoFile() {
		 vector <stLoginInfo> vLoginInfo;
		 fstream MyFile;
		 MyFile.open("LogFile.txt", ios::in);
		 if (MyFile.is_open())
		 {
			 string Line;
			 stLoginInfo OneLogin;
			 while (getline(MyFile, Line)) {
				 
				 OneLogin = ConvertLineToLoginInfo(Line);
				 vLoginInfo.push_back(OneLogin);
			 }
			 MyFile.close();
		 }
		 return vLoginInfo;
	 }

};
