#pragma once

#include <string>

/***************************************************
* @ Description Class Reader
*
* @ Gom cac thong tin ve mot cuon sach :
* + id : ID cua cuon ban doc (Kieu du lieu : string)
* + name : Ten cua ban doc (Kieu du lieu : string)
* + day_create : Ngay tao ban doc (Kieu du lieu : string)
***************************************************/
class Reader
{
public:
	std::string ID;
	std::string name;
	std::string date;

	void getData();

	//Getters
	std::string getID() { return ID; }
	std::string getName() { return name; }
	std::string getDate() { return date; }

	// Setters
	void setID(std::string id) { ID = id; }
	void setName(std::string n) { name = n; }
	void setDate(std::string d) { date = d; }

	void getReaderFile(std::string fileReaderID, std::string fileName, std::string fileDate);
	void display();
};
