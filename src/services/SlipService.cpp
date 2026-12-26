#include "services/SlipService.h"
#include "containers/LinkedList.h"
#include "models/Book.h"
#include "models/LoanSlip.h"
#include "models/Reader.h"
#include "services/BookService.h"
#include "ui/Menu.h"
#include "utils/Colors.h"
#include "utils/FileUtils.h"
#include "utils/DateUtils.h"

#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace {
void clearScreen() {
	#ifdef _WIN32
		system("cls");
	#else
		system("clear");
	#endif
	}

	string trimLine(string s) {
		if (!s.empty() && s.back() == '\r') s.pop_back();
		const auto first = s.find_first_not_of(" \t");
		if (first == string::npos) return "";
		const auto last = s.find_last_not_of(" \t");
		return s.substr(first, last - first + 1);
	}

	void ensureTrailingNewline(const string& path) {
		ifstream check(path, ios::binary | ios::ate);
		if (!check.is_open()) return;
		const auto size = check.tellg();
		if (size <= 0) return;

		check.seekg(-1, ios::end);
		char last = '\0';
		check.get(last);
		if (last != '\n') {
			ofstream fixNl(path, ios::app | ios::binary);
			if (fixNl.is_open()) {
				fixNl << '\n';
			}
		}
	}
}

/***************************************************
* @ Description Hien thi phieu muon
*
* @ return None
***************************************************/
void slipDisplay()
{
	clearScreen();

	cout << YELLOW << "*******************************************\n";
	cout << "*" << GREEN << "     Hien Thi Phieu Muon     " << YELLOW << "		  *\n";
	cout << "*******************************************\n\n" << RESET;

	string path = "LoanSlip.txt";

	if (fileIsEmpty(path))
	{
		cout << YELLOW << "File hien dang rong!" << RESET;
	}
	else
	{
		cout << GREEN << "SLIP NUMBER|BOOK ID|READER ID|BORROW DATE|PAYMENT DATE" << RESET << endl;

		ifstream f(path);
		string line;

		while (getline(f, line))
		{
			cout << trimLine(line) << '\n';
		}
		f.close();
	}
	backtrackLoanSlipConsole();
}

/***************************************************
* @ Description kiem tra ma nguoi doc
*
* @ return None
***************************************************/
bool checkReaderID(string readerID)
{
	string readerPath = "Reader.txt";


	fstream file(readerPath, ios::in);

	if (!file.is_open())
	{
		cout << RED << "Khong the mo file " << readerPath << "!\n" << RESET;
		return false;
	}

	string line;
	LinkedList<Reader>* list = new LinkedList<Reader>();

	while (getline(file, line))
	{
		//cout << line << endl;

		if (line.empty()) continue;

		char d = '|';
		vector<string> vec;
		tokenize(line, d, vec);
		if (vec[0] == readerID)
		{
			file.close();
			delete list;
			return true;
		}
		Reader readers;
		readers.getReaderFile(vec[0], vec[1], vec[2]);
		list->addTail(readers);
	}

	file.close();
	delete list;
	return false;
}

/***************************************************
* @ Description Tao phieu muon
*
* @ return None
***************************************************/
void createSlip()
{
	clearScreen();

	cout << YELLOW << "*******************************************\n";
	cout << "*" << GREEN << "     Tao Phieu Muon     " << YELLOW << "		  *\n";
	cout << "*******************************************\n\n" << RESET;

	string bookID, readerID;
	cout << YELLOW << "Nhap ma sach: " << RESET; cin >> bookID;
	cout << YELLOW << "Nhap ma ban doc: " << RESET; cin >> readerID;

	if (checkBookID(bookID) && checkReaderID(readerID))
	{
		updateBook(bookID);
		updateSlip(bookID, readerID);
		cout << GREEN << "\nDa muon sach thanh cong!\n" << RESET;

		backtrackLoanSlipConsole();
	}

	else if (!checkBookID(bookID))
	{
		cout << RED << "Ma sach khong hop le hoac da duoc muon!\n" << RESET;
		backtrackLoanSlipConsole();
		return;
	}
	else if (!checkReaderID(readerID))
	{
		cout << RED << "Ma ban doc khong ton tai!\n" << RESET;
		backtrackLoanSlipConsole();
		return;
	}

	backtrackLoanSlipConsole();
}

/***************************************************
* @ Description Tra phieu muon
*
* @ return None
***************************************************/
void returnSlip()
{
	clearScreen();

	cout << YELLOW << "*******************************************\n";
	cout << "*" << GREEN << "     Tra Phieu Muon     " << YELLOW << "		  *\n";
	cout << "*******************************************\n\n" << RESET;

	string slipNumber;
	cout << YELLOW << "Nhap so dinh danh cua phieu muon: " << RESET;
	cin >> slipNumber;

	// Loại bỏ khoảng trắng đầu và cuối chuỗi nhập vào
	slipNumber.erase(0, slipNumber.find_first_not_of(" \t"));
	slipNumber.erase(slipNumber.find_last_not_of(" \t") + 1);

	string bookPath = "Book.txt";
	string slipPath = "LoanSlip.txt";

	string bookID;
	int flag = 0;

	// Đọc và cập nhật phiếu mượn
	fstream file(slipPath, ios::in);
	if (!file.is_open())
	{
		cout << RED << "Khong the mo file: " << slipPath << RESET << endl;

		backtrackLoanSlipConsole();
		return;
	}

	string line;
	LinkedList<LoanSlip>* list = new LinkedList<LoanSlip>();

	while (getline(file, line))
	{
		char d = '|';
		vector<string> vec;
		tokenize(line, d, vec);

		if (vec.size() < 6)
		{
			//cout << RED << "Du lieu " << line << " khong hop le!\n" << RESET;

			//backtrackLoanSlipConsole();
			continue;
		}

		for (auto& v : vec)
		{
			v.erase(0, v.find_first_not_of(" \t"));
			v.erase(v.find_last_not_of(" \t") + 1);
		}

		if (vec[0] == slipNumber)
		{
			if (vec[5] == "0")
			{
				cout << RED << "\nPhieu muon da duoc tra roi!\n" << RESET;
				delete list;

				backtrackLoanSlipConsole();
				return;
			}
			bookID = vec[1];
			vec[5] = "0";
			flag = 1;
		}

		LoanSlip loanSlips;
		loanSlips.getSlipFile(vec[0], vec[1], vec[2], vec[3], vec[4], vec[5]);
		list->addTail(loanSlips);
	}
	file.close();

	if (flag == 0)
	{
		cout << RED << "Khong ton tai phieu muon!\n" << RESET;
		delete list;

		backtrackLoanSlipConsole();
		return;
	}

	fstream w(slipPath, ios::out | ios::trunc);
	if (!w.is_open())
	{
		cout << RED << "Khong the ghi file: " << slipPath << RESET << endl;
		delete list;

		backtrackLoanSlipConsole();
		return;
	}

	Node<LoanSlip>* tmp = list->_pHead;
	while (tmp != nullptr)
	{
		w << tmp->_data.getNumSlip() + "|" +
			tmp->_data.getBookID() + "|" +
			tmp->_data.getReaderID() + "|" +
			tmp->_data.getBorrowDate() + "|" +
			tmp->_data.getPaymentDate() + "|" +
			tmp->_data.getStatus();

		if (tmp->_pNext != nullptr)
		{
			w << "\n";
		}
		tmp = tmp->_pNext;
	}
	w.close();
	delete list;

	fstream fileBook(bookPath, ios::in);
	if (!fileBook.is_open())
	{
		cout << RED << "Khong the mo file: " << bookPath << endl;

		backtrackLoanSlipConsole();
		return;
	}

	LinkedList<Book>* listB = new LinkedList<Book>();
	while (getline(fileBook, line))
	{
		char d = '|';
		vector<string> vecBook;
		tokenize(line, d, vecBook);

		if (vecBook.size() < 9)
		{
			//cout << RED << "Du lieu khong hop le: " << line << RESET << endl;
			continue;
		}

		if (vecBook[0] == bookID)
		{
			vecBook[8] = "0";
		}

		Book x;
		x.getBookFile(vecBook[0], vecBook[1], vecBook[2], vecBook[3], vecBook[4], vecBook[5],
			vecBook[6], vecBook[7], vecBook[8]);
		listB->addTail(x);
	}
	fileBook.close();

	fstream wBook(bookPath, ios::out | ios::trunc);
	if (!wBook.is_open())
	{
		cout << RED << "Khong the ghi file: " << bookPath << RESET << endl;
		delete listB;

		backtrackLoanSlipConsole();
		return;
	}

	Node<Book>* tmpbook = listB->_pHead;
	while (tmpbook != nullptr)
	{
		wBook << tmpbook->_data.getID() + "|"
			+ tmpbook->_data.getTitle() + "|"
			+ tmpbook->_data.getAuthor() + "|"
			+ tmpbook->_data.getPublisher() + "|"
			+ tmpbook->_data.getPrice() + "|"
			+ tmpbook->_data.getReleaseDate() + "|"
			+ tmpbook->_data.getPages() + "|"
			+ tmpbook->_data.getEntryDate() + "|"
			+ tmpbook->_data.getStatus();

		if (tmpbook->_pNext != nullptr)
		{
			wBook << "\n";
		}
		tmpbook = tmpbook->_pNext;
	}
	wBook.close();
	delete listB;

	cout << GREEN << "\nSach da duoc tra thanh cong!\n" << RESET;

	backtrackLoanSlipConsole();
}

/***************************************************
* @ Description Cap nhat trang thai cua Phieu muon
*
* @ return None
***************************************************/
void updateSlip(string bookID, string readerID)
{
	string path = "LoanSlip.txt";
	fstream file(path, ios::in);

	if (!file.is_open())
	{
		cerr << "Khong the mo file LoanSlip.txt de doc!\n";
		return;
	}

	string line;
	LinkedList<LoanSlip>* list = new LinkedList<LoanSlip>();

	while (getline(file, line))
	{
		char d = '|';
		vector<string> vec;
		tokenize(line, d, vec);

		if (vec.size() < 6)
		{
			//cerr << "Du lieu khong hop le trong LoanSlip.txt!\n";
			continue;
		}

		LoanSlip loanSlips;
		loanSlips.getSlipFile(vec[0], vec[1], vec[2], vec[3], vec[4], vec[5]);
		list->addTail(loanSlips);
	}
	file.close();

	ensureTrailingNewline(path);
	fstream w(path, ios::out | ios::app);
	
	if (!w.is_open())
	{
		//cerr << "Khong the mo file LoanSlip.txt de ghi!\n";
		delete list;
		return;
	}

	w << "LS" << std::setw(3) << std::setfill('0') << (list->_iSize + 1) << "|"
		<< bookID << "|"
		<< readerID << "|"
		<< getDay() << "/" << getMonth() << "/" << getYear() << "|"
		<< getBack(getDay(), getMonth(), getYear()) << "|"
		<< "1\n";

	w.close();
	delete list;
}
