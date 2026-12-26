#include "auth/Auth.h"

#include <fstream>
#include <iostream>

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>

namespace {
char readCharNoEcho() {
    termios oldt{}, newt{};
    if (tcgetattr(STDIN_FILENO, &oldt) != 0) {
        return '\0';
    }
    newt = oldt;
    newt.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
    if (tcsetattr(STDIN_FILENO, TCSANOW, &newt) != 0) {
        return '\0';
    }

    char ch = 0;
    const ssize_t n = read(STDIN_FILENO, &ch, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return (n > 0) ? ch : '\0';
}
}  // namespace
#endif

using namespace std;

/***************************************************
- @ Description Ham ma hoa mat khau khi nhap
*
- @ return password
***************************************************/
string inputPassword() {
    string password = "";
    char ch;
    while (true) {
#ifdef _WIN32
        ch = _getch();
#else
        ch = readCharNoEcho();
#endif
        if (ch == 13 || ch == '\n') {
            cout << endl;
            break;
        } else if (ch == 8 || ch == 127) {
            if (!password.empty()) {
                password.pop_back();
                cout << "\b \b";
            }
        } else if (ch != '\0') {
            password += ch;
            cout << '*';
        }
    }
    return password;
}

/***************************************************
- @ Description Kiem tra dang nhap
*
- @ return bool (1 - Dung, 0 - Sai)
***************************************************/
bool checkAdmin(string username, string password) {
    string tmpuser, tmppass;
    ifstream admin("Admin.txt");
    if (!admin.is_open()) {
        cerr << "Khong mo duoc Admin.txt tai thu muc hien tai." << endl;
        return false;
    }
    admin >> tmpuser;
    admin >> tmppass;
    return (username == tmpuser && password == tmppass);
}