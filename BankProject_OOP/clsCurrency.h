#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "clsString.h"
using namespace std;
string CurrencyFileName = "Currencies.txt";
string Seperator = "#//#";
class clsCurrency
{
private:

	enum enMode { EmptyMode, UpdateMode };
	enMode _Mode;
	string _Country, _CurrencyCode, _CurrencyName;
	float _Rate;

	static string _ConvertCurrencyRecordToLine(clsCurrency Currency) {
		string Line="";
		Line += Currency.Country() + Seperator;
		Line += Currency.CurrencyCode() + Seperator;
		Line += Currency.CurrencyName() + Seperator;
		Line += to_string(Currency.Rate()) + Seperator;
		return Line;
	}

	static clsCurrency _ConvertLineToCurrencyRecord(string Line) {
		vector <string> Data = clsString::Split(Line, Seperator);
		clsCurrency Currency(enMode::UpdateMode, Data[0], Data[1], Data[2], stof(Data[3]));
		return Currency;
	}

	static vector <clsCurrency> _LoadCurrenciesData() {
		vector <clsCurrency> Data;
		fstream MyFile;
		MyFile.open(CurrencyFileName, ios::in);
		if (MyFile.is_open())
		{
			string Line;

			while (getline(MyFile, Line)) {
				clsCurrency CurrencyOne = _ConvertLineToCurrencyRecord(Line);
				Data.push_back(CurrencyOne);
			}
			MyFile.close();
		}
		return Data;
	}

	void _SaveCurrencyData(vector <clsCurrency> Data) {
		 
		fstream MyFile;
		MyFile.open(CurrencyFileName, ios::out);
		if (MyFile.is_open())
		{
			string Line;

			for (clsCurrency &i : Data)
			{
				Line = _ConvertCurrencyRecordToLine(i);
				MyFile << Line << endl;
			}
			MyFile.close();
		}
	}

	void _Update() {
		vector <clsCurrency> Data = _LoadCurrenciesData();
		for (clsCurrency& i : Data) {
			if (i.CurrencyCode() == CurrencyCode())
			{
				i = *this;
				break;
			}
		}
		_SaveCurrencyData(Data);
	}

	static clsCurrency _GetEmptyCurrencyObject()
	{
		return clsCurrency(enMode::EmptyMode, "", "", "", 0);
	}


public:

	clsCurrency(enMode Mode,string Country, string CurrencyCode, string CurrencyName, float Rate) {
		_Mode = Mode;
		_Country = Country;
		_CurrencyCode = CurrencyCode;
		_CurrencyName = CurrencyName;
		_Rate = Rate;
	}
	string Country() {
		return _Country;
	}
	string CurrencyCode() {
		return _CurrencyCode;
	}
	string CurrencyName() {
		return _CurrencyName;
	}
	float Rate() {
		return _Rate;
	}
	void UpdateRate(float Rate) {
		_Rate = Rate;
		_Update();
	}
	bool IsEmpty() {
		return (_Mode == EmptyMode);
	}
	
	static clsCurrency FindByConutry(string CountryName) {
		CountryName = clsString::UpperAllString(CountryName);
		vector <clsCurrency> Currencies = _LoadCurrenciesData();
		for (clsCurrency &i : Currencies)
		{
			if (clsString::UpperAllString(i.Country()) == CountryName) {
				return i;
			}
		}
		return _GetEmptyCurrencyObject();
	}

	static clsCurrency FindByCurrencyCode(string CurrencyCode) {
		CurrencyCode = clsString::UpperAllString(CurrencyCode);
		vector <clsCurrency> Currencies = _LoadCurrenciesData();
		for (clsCurrency& i : Currencies)
		{
			if (i.CurrencyCode() == CurrencyCode) {
				return i;
			}
		}

	}

	static bool IsExist(string CurrencyCode) {
		clsCurrency Currency = clsCurrency::FindByCurrencyCode(CurrencyCode);
		return (!Currency.IsEmpty());
	}
	static vector <clsCurrency> GetCurrenciesList() {
		return _LoadCurrenciesData();
	}
	float ConvertToUSD(float Amount) {
		return float (Amount / Rate());
	}
	float ConvertToOtherCurrencies(float Amount, clsCurrency Currency2){
		float USDAmount = ConvertToUSD(Amount);
		if (Currency2.CurrencyCode() == "USD")
		{
			return USDAmount;
		}
		return float(USDAmount * Currency2.Rate());
	
	}
};

