#include "models/LoanSlip.h"
#include "utils/Colors.h"
#include "utils/DateUtils.h"

#include <iostream>
#include <string>

using namespace std;

/**************************************************
* @ Description Ham lay du lieu tu ban phim
*
* @ return None
**************************************************/
void LoanSlip::getData()
{
	cout << YELLOW << "Nhap vao so phieu muon: " << RESET;
	cin >> numSlip;
	cout << YELLOW << "Nhap vao id cua sach: " << RESET;
	cin >> bookID;
	cout << YELLOW << "Nhap vao id cua ban doc: " << RESET;
	cin >> readerID;
	borrowDate = getDay() + "/" + getMonth() + "/" + getYear();
	paymentDate = getBack(getDay(), getMonth(), getYear());
	status = "0";
}

/**************************************************
* @ Description Ham lay du lieu tu file
*
* @ return None
**************************************************/
void LoanSlip::getSlipFile(string fileNumSlip, string fileBookID, string fileReaderID, string fileBorrowDate, string filePayment, string fileStatus)
{
	numSlip = fileNumSlip;
	bookID = fileBookID;
	readerID = fileReaderID;
	borrowDate = fileBorrowDate;
	paymentDate = filePayment;
	status = fileStatus;
}

/**************************************************
* @ Description Ham display du lieu
*
* @ return None
**************************************************/
void LoanSlip::display()
{
	cout << numSlip << "|" << bookID << "|" << readerID << "|" << borrowDate << "|" << paymentDate << "|" << status << endl;
}
