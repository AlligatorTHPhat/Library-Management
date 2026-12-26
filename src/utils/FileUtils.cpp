#include "utils/FileUtils.h"

#include <fstream>
#include <sstream>

using namespace std;

/***************************************************
* @ Description Kiem tra file co rong hay khong
*
* @ para : Ten file (string)
* @ return bool (1 - rong, 0 - khong rong)
***************************************************/
bool fileIsEmpty(string filename)
{
	ifstream pFile(filename);
	return pFile.peek() == std::ifstream::traits_type::eof();
}

/***************************************************
* @ Description Chuyen tu chuoi string sang vector
*
* @ return None
***************************************************/
void tokenize(string& str, char delim, vector<string>& out)
{
	stringstream ss(str);
	string token;

	// Chia chuỗi bằng dấu phân cách và loại bỏ khoảng trắng thừa
	while (getline(ss, token, delim)) {
		// Xóa khoảng trắng ở đầu và cuối chuỗi token
		token.erase(0, token.find_first_not_of(" \t"));  // Bỏ khoảng trắng đầu
		token.erase(token.find_last_not_of(" \t") + 1); // Bỏ khoảng trắng cuối

		// Nếu token không phải là chuỗi trống, thêm vào vector
		if (!token.empty()) {
			out.push_back(token);
		}
	}
}
