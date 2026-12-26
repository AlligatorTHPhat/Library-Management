#define _CRT_SECURE_NO_WARNINGS
#include "utils/DateUtils.h"

#include <ctime>

using namespace std;

/***************************************************
* @ Description Ham lay ngay hien tai
*
* @ return day (kieu du lieu string)
***************************************************/
string getDay() {
	time_t present = time(0);

	tm* ltm = localtime(&present);
	string day;
	day = to_string(ltm->tm_mday);
	return day;
}

/***************************************************
* @ Description Ham lay thang hien tai
*
* @ return thang (kieu du lieu string)
***************************************************/
string getMonth()
{
	time_t present = time(0);

	tm* ltm = localtime(&present);
	string month;
	month = to_string(1 + ltm->tm_mon);
	return month;
}

/***************************************************
* @ Description Ham lay nam hien tai
*
* @ return nam (kieu du lieu string)
***************************************************/
string getYear()
{
	time_t present = time(0);

	tm* ltm = localtime(&present);
	string year;
	year = to_string(1900 + ltm->tm_year);
	return year;
}

/***************************************************
* @ Description Ham lay ngay thang nam sau khi + them 7 ngay
*
* @ return ngay/thang/nam (kieu du lieu string)
*
* @ para :
* string day, string mon, string year
***************************************************/
string getBack(string day, string mon, string year)
{
	int _day, _mon, _year;
	_day = stoi(day);
	_mon = stoi(mon);
	_year = stoi(year);

	if (_mon == 2 && _day > 21)
	{
		mon += 1;
		_day = _day + 7 - 28;
	}
	else
	{
		_day += 7;
	}
	return to_string(_day) + "/" + to_string(_mon) + "/" + to_string(_year);
	if ((_mon == 1 || _mon == 3 || _mon == 5 || _mon == 7 || _mon == 8 || _mon == 10) && _day > 24)
	{
		_mon += 1;
		_day = _day + 7 - 31;
	}
	else
	{
		_day += 7;
	}
	return to_string(_day) + "/" + to_string(_mon) + "/" + to_string(_year);
	if ((_mon == 4 || _mon == 6 || _mon == 9 || _mon == 11) && _day > 23)
	{
		_mon += 1;
		_day = _day + 7 - 30;
	}
	else
	{
		_day += 7;
	}
	return to_string(_day) + "/" + to_string(_mon) + "/" + to_string(_year);
	if (_mon == 12 && _day > 24)
	{
		_year += 1;
		_mon = 1;
		_day = _day + 7 - 31;
	}
	else
	{
		_day += 7;
	}
	return to_string(_day) + "/" + to_string(_mon) + "/" + to_string(_year);
}
