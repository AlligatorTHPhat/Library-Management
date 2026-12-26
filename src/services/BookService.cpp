#include "services/BookService.h"
#include "containers/LinkedList.h"
#include "models/Book.h"
#include "ui/Menu.h"
#include "utils/Colors.h"
#include "utils/FileUtils.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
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
* @ Description Display nhung cuon sach hien co trong csdl
*
* @ return None
***************************************************/
void bookDisplay()
{
	clearScreen();

	cout << YELLOW << "*******************************************\n";
	cout << "*" << GREEN << "     Hien Thi Sach     " << YELLOW << "		  *\n";
	cout << "*******************************************\n\n" << RESET;

	string path = "Book.txt";
	if (fileIsEmpty(path))
	{
		ofstream write("Book.txt");
		string text;
		cout << YELLOW << "File hien dang rong, vui long them sach vao:\n" << RESET;

		Book s1;
		s1.getData();
		text = s1.getID() + "|" + s1.getTitle() + "|" + s1.getAuthor() + "|" +
			s1.getPublisher() + "|" + s1.getPrice() + "|" + s1.getReleaseDate() + "|" +
			s1.getPages() + "|" + s1.getEntryDate() + "|" + s1.getStatus();

		write << text << endl;
		write.close();
	}
	else
	{
		cout << GREEN << "BOOK ID|TITLE|AUTHOR|PUBLISHER|PRICE|RELEASE DATE|PAGES|ENTRY DATE|STATUS\n" << RESET;

		ifstream f(path);
		string line;
		while (getline(f, line)) {
			cout << trimLine(line) << '\n';
		}
		f.close();
	}
	backtrackBookConsole();
}

/***************************************************
* @ Description Them sach vao file text
*
* @ return None
***************************************************/
void addBook()
{
	clearScreen();

	cout << YELLOW << "*******************************************\n";
	cout << "*" << GREEN << "      Them Sach     " << YELLOW << "		  *\n";
	cout << "*******************************************\n\n" << RESET;

	LinkedList<Book> bookList;

	// Đọc danh sách sách từ file
	ifstream inFile("Book.txt");
	if (inFile)
	{
		string line;
		while (getline(inFile, line))
		{
			stringstream ss(line);
			string id, title, author, publisher, price, releaseDate, pages, entryDate, status;

			getline(ss, id, '|');
			getline(ss, title, '|');
			getline(ss, author, '|');
			getline(ss, publisher, '|');
			getline(ss, price, '|');
			getline(ss, releaseDate, '|');
			getline(ss, pages, '|');
			getline(ss, entryDate, '|');
			getline(ss, status, '|');

			Book book;
			book.getBookFile(id, title, author, publisher, price, releaseDate, pages, entryDate, status);
			bookList.addTail(book);
		}
		inFile.close();
	}

	Book newBook;
	newBook.getData();

	Node<Book>* current = bookList._pHead;
	while (current != nullptr)
	{
		Book existingBook = current->_data;
		if (existingBook.getID() == newBook.getID() ||
			(existingBook.getTitle() == newBook.getTitle() && existingBook.getAuthor() == newBook.getAuthor()))
		{
			cout << RED << "\nSach da ton tai voi ID hoac ten sach va tac gia trung!" << RESET << endl;
			backtrackBookConsole();
			return;
		}
		current = current->_pNext;
	}

	bookList.addTail(newBook);

	cout << GREEN << "\nThem sach thanh cong!" << RESET << endl;

	ensureTrailingNewline("Book.txt");
	ofstream outFile("Book.txt", ios::app);
	if (!outFile)
	{
		cout << RED << "Khong the mo file!" << RESET << endl;

		backtrackBookConsole();
		return;
	}

	outFile << newBook.getID() << "|"
		<< newBook.getTitle() << "|"
		<< newBook.getAuthor() << "|"
		<< newBook.getPublisher() << "|"
		<< newBook.getPrice() << "|"
		<< newBook.getReleaseDate() << "|"
		<< newBook.getPages() << "|"
		<< newBook.getEntryDate() << "|"
		<< newBook.getStatus() << "\n";

	outFile.close();

	backtrackBookConsole();
}

/***************************************************
* @ Description Xoa sach khoi file text
*
* @ return None
***************************************************/
void deleteBook()
{
	clearScreen();

	cout << YELLOW << "*******************************************\n";
	cout << "*" << GREEN << "      Xoa Sach     " << YELLOW << "		  *\n";
	cout << "*******************************************\n\n" << RESET;

	string fileName = "Book.txt", bookID;

	ifstream inputFile(fileName);

	if (!inputFile.is_open())
	{
		cout << RED << "Khong the mo file " << RESET << fileName << RED << " de doc!\n" << RESET;
		return;
	}

	cout << YELLOW << "Nhap ID sach can xoa: " << RESET; cin >> bookID;

	vector<string> fileLines;
	bool found = false;

	string line;
	while (getline(inputFile, line))
	{
		line = trimLine(line);
		if (line.empty()) continue;

		const auto delimPos = line.find('|');
		string currentID = (delimPos == string::npos) ? line : trimLine(line.substr(0, delimPos));
		
		if (currentID != bookID)
		{
			fileLines.push_back(line);
		}
		else
		{
			found = true;
		}
	}
	inputFile.close();

	if (!found)
	{
		cout << RED << "Khong tim thay cuon sach co ID " << RESET << bookID << RED << "!\n" << RESET;

		backtrackBookConsole();
		return;
	}

	// Mở lại file để ghi dữ liệu mới
	ofstream outputFile(fileName, ios::trunc);
	if (!outputFile.is_open())
	{
		cout << RED << "Khong the mo file " RESET << fileName << RED << " de ghi!\n" << RESET;

		backtrackBookConsole();
		return;
	}

	// Ghi lại các dòng không chứa sách cần xóa vào file
	for (auto fileLine : fileLines)
	{
		outputFile << fileLine << endl;
	}
	outputFile.close();

	cout << GREEN << "Cuon sach co ID " << RESET << bookID << GREEN << " da duoc xoa thanh cong!\n" << RESET;

	backtrackBookConsole();
}

/***************************************************
* @ Description kiem tra ma sach
*
* @ return None
***************************************************/
bool checkBookID(string bookID)
{
	string bookPath = "Book.txt";

	fstream file(bookPath, ios::in);

	if (!file.is_open())
	{
		cout << RED << "Khong the mo file Book.txt!\n" << RESET << endl;
		return false;
	}

	string line;
	LinkedList<Book>* list = new LinkedList<Book>();

	while (getline(file, line))
	{
		char d = '|';
		vector<string> vec;
		tokenize(line, d, vec);

		if (vec.size() < 9)
		{
			cout << RED << "Du lieu khong hop le! " << line << "\n" << RESET;
			continue;
		}

		if (vec[0] == bookID && vec[8] == "0")
		{
			file.close();
			delete list;
			return true;
		}

		Book books;
		books.getBookFile(vec[0], vec[1], vec[2], vec[3], vec[4], vec[5], vec[6], vec[7], vec[8]);
		list->addTail(books);
	}

	file.close();
	delete list;
	return false;
}

/***************************************************
* @ Description Cap nhat trang thai cua Sach
*
* @ return None
***************************************************/
void updateBook(string bookID)
{
	string path = "Book.txt";

	fstream file(path, ios::in);
	if (!file.is_open())
	{
		cout << RED << "Khong the mo file Book.txt de doc!\n" << RESET;
		return;
	}

	string line;
	LinkedList<Book>* list = new LinkedList<Book>();

	while (getline(file, line))
	{
		char d = '|';
		vector<string> vec;
		tokenize(line, d, vec);

		if (vec.size() < 9)
		{
			//cout << "Du lieu khong hop le! " << line << endl;
			continue;
		}

		if (vec[0] == bookID)
		{
			vec[8] = "1";
		}

		Book books;
		books.getBookFile(vec[0], vec[1], vec[2], vec[3], vec[4], vec[5], vec[6], vec[7], vec[8]);
		list->addTail(books);
	}
	file.close();

	fstream w(path, ios::out | ios::trunc);

	if (!w.is_open())
	{
		//cerr << "Khong the mo file de ghi!\n";
		delete list;
		return;
	}

	Node<Book>* tmp = list->_pHead;
	while (tmp != nullptr)
	{
		w << tmp->_data.getID() + "|" + tmp->_data.getTitle() + "|" +
			tmp->_data.getAuthor() + "|" + tmp->_data.getPublisher() + "|" +
			tmp->_data.getPrice() + "|" + tmp->_data.getReleaseDate() + "|" +
			tmp->_data.getPages() + "|" + tmp->_data.getEntryDate() + "|" +
			tmp->_data.getStatus();
		if (tmp->_pNext != nullptr)
			w << "\n";
		tmp = tmp->_pNext;
	}
	w.close();
	delete list;

}
