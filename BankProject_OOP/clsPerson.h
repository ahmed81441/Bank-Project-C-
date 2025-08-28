#pragma once
#include <string>
using namespace std;
#include <iostream>
class clsPerson
{
private:
	string _FristName;
	string _LastName;
	string _PhoneNumber;
	string _Email;

public:
	string GetFristName() {
		return _FristName;
	}
	void SetFristName(string FristName) {
		_FristName = FristName;
	}
	__declspec(property(get = GetFristName, put = SetFristName)) string FristName;
	string GetLastName() {
		return _LastName;
	}
	void SetLastName(string LastName) {
		_LastName = LastName;
	}
	__declspec(property(get = GetLastName, put = SetLastName)) string LastName;
	string GetPhoneNumber() {
		return _PhoneNumber;
	}
	void SetPhoneNumber(string PhoneNumber) {
		_PhoneNumber = PhoneNumber;
	}
	__declspec(property(get = GetPhoneNumber, put = SetPhoneNumber)) string PhoneNumber;
	string GetEmail() {
		return _Email;
	}
	void SetEmail(string Email) {
		_Email = Email;
	}
	__declspec(property(get = GetEmail, put = SetEmail)) string Email;
	
	string GetFullName() {
		return _FristName + " " + _LastName;
	}
	clsPerson() {
		_FristName = "";
		_LastName = "";
		_PhoneNumber = "";
		_Email = "";
	};
	clsPerson(string FristName, string LastName, string PhoneNumber, string Email)
	{
		_FristName = FristName;
		_LastName = LastName;
		_PhoneNumber = PhoneNumber;
		_Email = Email;
	}

};

