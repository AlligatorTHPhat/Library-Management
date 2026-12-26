#include "ui/Menu.h"
#include "services/BookService.h"
#include "services/SlipService.h"
#include "utils/Colors.h"

#include <cstdlib>
#include <iostream>
#include <string>

using namespace std;

/***************************************************
* @ Description Giao dien chinh
*
* @ return None
***************************************************/
void mainConsole()
{
	system("cls");

	cout << YELLOW << "*******************************************\n";
	cout << "*" << GREEN << "      Quan Ly Thu Vien     " << YELLOW << "		  *\n";
	cout << "*******************************************\n\n" << RESET;

	int choice;
	cout << "1. Quan ly Sach\n";
	cout << "2. Quan ly Phieu Muon\n";
	cout << "3. Thoat\n\n";
	cout << YELLOW << "Hay nhap lua chon cua ban: " << RESET;
	cin >> choice;
	if (choice == 1)
	{
		bookConsole();
	}
	else if (choice == 2)
	{
		slipConsole();
	}
	else
	{
		cout << RED << "\nKet thuc chuong trinh!\n" << RESET;
		exit(1);
	}
}

/***************************************************
* @ Description Giao dien Quan ly sach
*
* @ return None
***************************************************/
void bookConsole()
{
	system("cls");
	int choice;

	cout << YELLOW << "*******************************************\n";
	cout << "*" << GREEN << "      Quan Ly Sach     " << YELLOW << "		  *\n";
	cout << "*******************************************\n\n" << RESET;

	cout << "1. Nhan nut \"1\" de hien thi thong tin sach\n";
	cout << "2. Nhan nut \"2\" de them sach\n";
	cout << "3. Nhan nut \"3\" de xoa sach\n";
	cout << "4. Nhan nut \"4\" de quay ve mainConsole\n";
	cout << "5. Nhan nut \"5\" de thoat chuong trinh\n\n";


	while (true)
	{
		cout << YELLOW << "Hay nhap lua chon cua ban: " << RESET;
		cin >> choice;

		if (choice == 1)
		{
			bookDisplay();
		}
		else if (choice == 2)
		{
			addBook();
		}
		else if (choice == 3)
		{
			deleteBook();
		}
		else if (choice == 4)
		{
			mainConsole();
		}
		else if (choice == 5)
		{
			cout << RED << "Ket thuc chuong trinh!\n" << RESET;
			exit(0);
		}
		else
		{
			cout << RED << "Lua chon khong hop le. Ket thuc chuong trinh!\n" << RESET;
			exit(0);
		}
	}
}

/***************************************************
* @ Description Giao dien Quan ly phieu muon
*
* @ return None
***************************************************/
void slipConsole()
{
	system("cls");
	int choice;

	cout << YELLOW << "*******************************************\n";
	cout << "*" << GREEN << "     Quan Ly Phieu Muon     " << YELLOW << "		  *\n";
	cout << "*******************************************\n\n" << RESET;

	cout << "1. Nhan nut \"1\" de hien thi thong tin phieu muon.\n";
	cout << "2. Nhan nut \"2\" de muon sach.\n";
	cout << "3. Nhan nut \"3\" de tra sach.\n";
	cout << "4. Nhan nut \"4\" de quay ve mainConsole.\n";
	cout << "5. Nhan nut \"5\" de thoat chuong trinh.\n\n";


	while (true)
	{
		cout << YELLOW << "Hay nhap lua chon cua ban: " << RESET;
		cin >> choice;

		if (choice == 1)
		{
			slipDisplay();
		}
		else if (choice == 2)
		{
			createSlip();
		}
		else if (choice == 3)
		{
			returnSlip();
		}
		else if (choice == 4)
		{
			mainConsole();
		}
		else if (choice == 5)
		{
			cout << RED << "Ket thuc chuong trinh!\n" << RESET;
			exit(0);
		}
		else
		{
			cout << RED << "Lua chon khong hop le. Ket thuc chuong trinh!\n" << RESET;
			exit(0);
		}
	}
}

/***************************************************
* @ Description Quay lai console danh cho book
*
* @ return None
***************************************************/
void backtrackBookConsole()
{
	string choice;
	cout << "\n1. Chon \"1\" de tro ve bookConsole\n";
	cout << "2. Chon  \"2\" de tro ve mainConsole\n";
	cout << "3. Thoat chuong trinh\n\n";
	cout << YELLOW << "Hay nhap su lua chon cua ban: " << RESET;

	cin >> choice;

	bool rightChoice = false;
	while (!rightChoice)
	{
		if (choice == "1")
			bookConsole(), rightChoice = true;
		else if (choice == "2")
			mainConsole(), rightChoice = true;
		else if (choice == "3")
		{
			cout << RED << "\nKet thuc chuong trinh!\n" << RESET;
			exit(0);
		}
		else
		{
			cout << RED << "\nLua chon khong hon le. Ket thuc chuong trinh!\n" << RESET;
			exit(0);
		}
	}
}

/***************************************************
* @ Description Quay lai console danh cho loan slip
*
* @ return None
***************************************************/
void backtrackLoanSlipConsole()
{
	string choice;
	cout << "\n1. Chon \"1\" de tro ve slipConsole\n";
	cout << "2. Chon  \"2\" de tro ve mainConsole\n";
	cout << "3. Thoat chuong trinh\n\n";
	cout << "Hay nhap su lua chon cua ban: ";

	cin >> choice;

	bool rightChoice = false;
	while (!rightChoice)
	{
		if (choice == "1")
			slipConsole(), rightChoice = true;
		else if (choice == "2")
			mainConsole(), rightChoice = true;
		else if (choice == "3")
		{
			cout << "\nKet thuc chuong trinh!\n";
			exit(0);
		}
		else
		{
			cout << RED << "\nLua chon khong hoP le! Ket thuc chuong trinh!\n" << RESET;
			exit(0);
		}
	}
}
