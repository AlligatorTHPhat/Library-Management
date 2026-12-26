#include "auth/Auth.h"
#include "ui/Menu.h"
#include "utils/Colors.h"

#include <cstdlib>
#include <iostream>
#include <string>

using namespace std;

/***************************************************
* @ Description Ham MAIN
*
* @ return 0;
***************************************************/
int main()
{
	string username;
	string password;
	int count = 0;

	while (true)
	{
		cout << YELLOW << "*******************************************\n";
		cout << "*" << GREEN << "      Dang Nhap He Thong     " << YELLOW << "		  *\n";
		cout << "*******************************************\n\n" << RESET;

		cout << YELLOW << "  User:      " << RESET;
		cin >> username;
		cout << YELLOW << "  Password:  " << RESET;
		password = inputPassword();
		if (checkAdmin(username, password) == true)
		{
			mainConsole();
			break;
		}
		else
		{
			cout << RED << "Nhap sai, moi nhap lai!" << RESET << endl;
			count += 1;
		}
		if (count == 3)
		{
			cout << RED << "SAI MAT KHAU QUA NHIEU!\n\nKet thuc chuong trinh!\n" << RESET;
			exit(0);
		}
	}
	return 0;
}
