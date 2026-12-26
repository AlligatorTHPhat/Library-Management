#include "models/Reader.h"
#include "utils/Colors.h"
#include "utils/DateUtils.h"

#include <iostream>
#include <string>

using namespace std;

void Reader::getData()
{
	cout << YELLOW << "Nhap id: " << RESET;
	cin >> ID;
	cout << YELLOW << "Nhap ho va ten: " << RESET;
	getline(std::cin, name);
	date = getDay() + "/" + getMonth() + "/" + getYear();
}

/**************************************************
* @ Description Ham lay du lieu tu file
*
* @ return None
**************************************************/
void Reader::getReaderFile(string fileReaderID, string fileName, string fileDate)
{
	ID = fileReaderID;
	name = fileName;
	date = fileDate;
}

/**************************************************
* @ Description Ham display du lieu cua ban doc
*
* @ return None
**************************************************/
void Reader::display()
{
	cout << ID << "|" << name << "|" << date << endl;
}
