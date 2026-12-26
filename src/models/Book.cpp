#include "models/Book.h"
#include "utils/Colors.h"
#include "utils/DateUtils.h"

#include <iostream>
#include <string>

using namespace std;

/**********************************************
* @ Description ham nhap du lieu cuon sach
*
* @ return : None
**********************************************/
void Book::getData()
{
	cout << YELLOW << "Nhap id : " << RESET;
	cin >> ID;
	cin.ignore();
	cout << YELLOW << "Nhap ten sach : " << RESET;
	getline(std::cin, title);
	cout << YELLOW << "Nhap ten tac gia: " << RESET;
	getline(std::cin, author);
	cout << YELLOW << "Nhap ten nha xuat ban: " << RESET;
	getline(std::cin, publisher);
	cout << YELLOW << "Nhap gia sach: " << RESET;
	cin >> price;
	cout << YELLOW << "Nhap nam xuat ban: " << RESET;
	cin >> releaseDate;
	cout << YELLOW << "Nhap so trang: " << RESET;
	cin >> pages;
	entryDate = getDay() + "/" + getMonth() + "/" + getYear();
	status = "0";
}

/**************************************************
* @ Description Ham doc du lieu tu file
*
* @ return None
**************************************************/
void Book::getBookFile(string fileBookID, string fileTitle, string fileAuthor, string filePublisher, string filePrice, string fileReleaseDate, string filePages, string fileEntryDate, string fileStatus)
{
	ID = fileBookID;
	title = fileTitle;
	author = fileAuthor;
	publisher = filePublisher;
	price = filePrice;
	releaseDate = fileReleaseDate;
	pages = filePages;
	entryDate = fileEntryDate;
	status = fileStatus;
}

/**************************************************
* @ Description Ham display du lieu
*
* @ return None
**************************************************/
void Book::display()
{
	cout << ID << "|" << title << "|" << author << "|" << publisher << "|" << price << "|" << releaseDate << "|" << pages << " | " << entryDate << "|" << status << endl;
}
